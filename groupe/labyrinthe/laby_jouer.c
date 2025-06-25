#include "../parcours/a_star.h"
#include "../parcours/bfs.h"
#include "../parcours/dijkstra.h"
#include "../parcours/fisher-yate.h"
#include "afficher_laby.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10  // Largeur du labyrinthe
#define HEIGHT 10 // Hauteur du labyrinthe
#define TILE_SIZE 96

#define FRAME_WIDTH 32
#define FRAME_HEIGHT 32
#define FRAME_COUNT 4
#define ANIMATION_SPEED 100 // Millisecondes par frame

#define ATTACK_FRAME_COUNT 4
#define ATTACK_FRAME_W 16
#define ATTACK_FRAME_H 16
#define ATTACK_DURATION_MS 200

#define NUM_COINS 10

typedef struct
{
    int cx, cy;
    int alive;
} Coin;

Coin coins[NUM_COINS];

int pickup_px[NUM_COINS] = {0};     // position x (case)
int pickup_py[NUM_COINS] = {0};     // position y (case)
int pickup_frame[NUM_COINS] = {0};  // frame courante 0‑5
int pickup_active[NUM_COINS] = {0}; // 0 = libre, 1 = anim en cours

const Uint32 PICKUP_DELAY = 80;
int coins_collected = 0;

int attaque_en_cours = 0;
Uint32 debut_attaque = 0;

int atk_dx = 1, atk_dy = 0; /* vecteur de l’effet (1,0)=droite) */
double atk_angle = 0.0;     /* rotation en degrés            */
SDL_RendererFlip atk_flip = SDL_FLIP_NONE;

SDL_Texture *charger_textures(SDL_Renderer *renderer, const char *filename)
{
    SDL_Surface *surface = IMG_Load(filename);
    if (!surface)
    {
        printf("Erreur chargement %s: %s\n", filename, IMG_GetError());
        exit(1);
    }
    SDL_Texture *tileset = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    return tileset;
}

SDL_Color get_gradient_color(int value, int max)
{
    SDL_Color color;
    if (max == 0)
    {
        color.r = 0;
        color.g = 255;
        color.b = 0; // Full green
    }
    else
    {
        float ratio = (float)value / max;
        color.r = (Uint8)(255 * ratio);       // Va de 0 à 255
        color.g = (Uint8)(255 * (1 - ratio)); // Va de 255 à 0
        color.b = 0;
    }
    color.a = 255;
    return color;
}

void afficher_joueur(SDL_Renderer *renderer, SDL_Texture *texture,
                     float x, float y, int frame, int orientation)
{
    SDL_Rect src = {frame * FRAME_WIDTH, 0, FRAME_WIDTH, FRAME_HEIGHT};
    SDL_Rect dst = {(int)x, (int)y, TILE_SIZE, TILE_SIZE};

    SDL_RendererFlip flip = (orientation == -1) ? SDL_FLIP_HORIZONTAL
                                                : SDL_FLIP_NONE;

    SDL_RenderCopyEx(renderer, texture, &src, &dst, 0, NULL, flip);
}

void start_attack(int dx, int dy, Uint32 now)
{
    attaque_en_cours = 1;
    debut_attaque = now;
    atk_dx = dx;
    atk_dy = dy;

    /* angle + flip pour orienter le même sprite */
    if (dx == 1 && dy == 0)
    {
        atk_angle = 0;
        atk_flip = SDL_FLIP_NONE;
    } /* droite */
    else if (dx == -1 && dy == 0)
    {
        atk_angle = 0;
        atk_flip = SDL_FLIP_HORIZONTAL;
    } /* gauche */
    else if (dx == 0 && dy == -1)
    {
        atk_angle = -90;
        atk_flip = SDL_FLIP_NONE;
    } /* haut   */
    else if (dx == 0 && dy == 1)
    {
        atk_angle = 90;
        atk_flip = SDL_FLIP_NONE;
    } /* bas    */
}

int main()
{
    srand(time(NULL));

    // Position du joueur
    float joueur_x, joueur_y, cible_x, cible_y;
    float x_affiche = 0, y_affiche = 0;
    float start_x_pixel = 0, start_y_pixel = 0;
    float target_x_pixel = 0, target_y_pixel = 0;

    arete aretes[HEIGHT * WIDTH * 2];
    int nb_ar = 0;
    int matrice[WIDTH][HEIGHT];
    char laby[2 * HEIGHT + 1][2 * WIDTH + 1];
    int numero_case_sortie;
    int num_sortie_text_x, num_sortie_text_y;
    int noeud_joueur = (HEIGHT / 2) * WIDTH + (WIDTH / 2);

    int buffered_dx = 0, buffered_dy = 0;
    int buffer_actif = 0;

    // Génération du labyrinthe
    remplir_matrice(matrice);
    crea_laby(laby, aretes, &nb_ar, matrice, &numero_case_sortie, 1, 0.4, &num_sortie_text_x, &num_sortie_text_y);

    joueur_x = (float)(noeud_joueur % WIDTH);
    joueur_y = (float)(noeud_joueur / WIDTH);
    cible_x = joueur_x;
    cible_y = joueur_y;

    int placed = 0;
    while (placed < NUM_COINS)
    {
        int idx = rand() % (WIDTH * HEIGHT);
        int cx = idx % WIDTH;
        int cy = idx / WIDTH;

        // c ase libre
        if (matrice[cy][cx] != 0)
            continue;

        // pas sur le joueur et pas la ou ya deja piece
        if (cx == (int)joueur_x && cy == (int)joueur_y)
            continue;

        int dupe = 0;
        for (int k = 0; k < placed; ++k)
            if (coins[k].cx == cx && coins[k].cy == cy)
            {
                dupe = 1;
                break;
            }
        if (dupe)
            continue;

        coins[placed].cx = cx;
        coins[placed].cy = cy;
        coins[placed].alive = 1;
        ++placed;
    }

    int orientation = 1;

    int annulation_mouvement = 0;

    // Initialisation SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("Erreur SDL_Init : %s\n", SDL_GetError());
        return 1;
    }

    if (IMG_Init(IMG_INIT_PNG) == 0)
    {
        printf("Erreur IMG_Init : %s\n", IMG_GetError());
        SDL_Quit();
        return 1;
    }

    if (TTF_Init() == -1)
    {
        printf("Erreur TTF_Init : %s\n", TTF_GetError());
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    TTF_Font *font = TTF_OpenFont("KRUNCH.ttf", 32);
    if (!font)
    {
        printf("Erreur police : %s\n", TTF_GetError());
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Labyrinthe",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          WIDTH * TILE_SIZE, HEIGHT * TILE_SIZE,
                                          0);
    if (!window)
    {
        printf("Erreur SDL_CreateWindow : %s\n", SDL_GetError());
        TTF_CloseFont(font);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer)
    {
        printf("Erreur SDL_CreateRenderer : %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        TTF_CloseFont(font);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Texture *tileset = charger_textures(renderer, "Tileset.png");
    if (!tileset)
    {
        printf("Erreur chargement tileset\n");
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_CloseFont(font);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Texture *joueur_texture = IMG_LoadTexture(renderer, "sprite_perso/sprites/knight.png");
    if (!joueur_texture)
    {
        printf("Erreur sprite : %s\n", IMG_GetError());
        SDL_DestroyTexture(tileset);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_CloseFont(font);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Texture *coinTexture = IMG_LoadTexture(renderer, "coin_anim_strip_6.png");
    if (!coinTexture)
    {
        SDL_Log("Erreur chargement texture : %s", SDL_GetError());
    }

    int frameWidth = 8;
    int frameHeight = 8;
    int numFrames = 6;

    SDL_Rect srcRects[6];
    for (int i = 0; i < numFrames; ++i)
    {
        srcRects[i].x = i * frameWidth;
        srcRects[i].y = 0;
        srcRects[i].w = frameWidth;
        srcRects[i].h = frameHeight;
    }

    SDL_Texture *attack_texture = IMG_LoadTexture(renderer, "sword_effect.png");
    if (!attack_texture)
    {
        printf("Erreur sword_effect : %s\n", IMG_GetError());
    }

    // Animation & événement
    int current_frame = 0;
    Uint32 last_frame_time = 0;

    int en_mouvement = 0;
    Uint32 temps_debut_mouvement = 0;
    const Uint32 DUREE_ANIMATION = 250;

    int quit = 0;
    int dx = 0, dy = 0;
    Uint32 last_move_time = SDL_GetTicks();

    int frame_pieces = 0;
    Uint32 lastTime_pieces = SDL_GetTicks();
    Uint32 animDelay_pieces = 100;

    SDL_Texture *pickupTexture = IMG_LoadTexture(renderer, "coin_pickup_anim_strip_6.png");
    if (!pickupTexture)
    {
        SDL_Log("Erreur chargement pickup : %s", SDL_GetError());
    }

    SDL_Rect pickupSrc[6];
    for (int i = 0; i < 6; ++i)
    {
        pickupSrc[i].x = i * frameWidth; // 8 px comme la piece
        pickupSrc[i].y = 0;
        pickupSrc[i].w = frameWidth;
        pickupSrc[i].h = frameHeight;
    }

    while (!quit)
    {
        Uint32 now = SDL_GetTicks();
        SDL_Event e;
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
                quit = 1;
            else if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE)
                quit = 1;
            else if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_SPACE)
            {
                if (en_mouvement)
                {
                    annulation_mouvement = 1;

                    // pos sprite
                    float prog = (float)(now - temps_debut_mouvement) / DUREE_ANIMATION;
                    if (prog > 1.0f)
                        prog = 1.0f;

                    // calcul ou se trouve le pixel a l'instant ou on annule
                    start_x_pixel = start_x_pixel + (target_x_pixel - start_x_pixel) * prog;
                    start_y_pixel = start_y_pixel + (target_y_pixel - start_y_pixel) * prog;

                    // cible = case de départ (où se trouve encore le joueur
                    target_x_pixel = joueur_x * TILE_SIZE;
                    target_y_pixel = joueur_y * TILE_SIZE;
                    cible_x = joueur_x;
                    cible_y = joueur_y;

                    temps_debut_mouvement = now; // relance anim
                    en_mouvement = 1;
                    buffer_actif = 0;
                    buffered_dx = 0;
                    buffered_dy = 0;
                }
            }
            if (e.type == SDL_KEYDOWN)
            {
                SDL_Keycode key = e.key.keysym.sym;

                if (key == SDLK_z)
                {
                    if (!en_mouvement)
                    {
                        dx = -1;
                        dy = 0; // déplacement haut
                    }
                    start_attack(0, -1, now); // attaque haut
                }
                else if (key == SDLK_s)
                {
                    if (!en_mouvement)
                    {
                        dx = 1;
                        dy = 0; // déplacement bas
                    }
                    start_attack(0, 1, now); // attaque bas
                }
                else if (key == SDLK_q)
                {
                    if (!en_mouvement)
                    {
                        dx = 0;
                        dy = -1; // déplacement gauche
                    }
                    start_attack(-1, 0, now); // attaque gauche
                }
                else if (key == SDLK_d)
                {
                    if (!en_mouvement)
                    {
                        dx = 0;
                        dy = 1; // déplacement droite
                    }
                    start_attack(1, 0, now); // attaque droite
                }
            }
            else if (e.type == SDL_KEYDOWN)
            {
                switch (e.key.keysym.sym)
                {
                case SDLK_LEFT:
                    if (en_mouvement)
                    {
                        buffered_dx = 0;
                        buffered_dy = -1;
                        buffer_actif = 1;
                    }
                    break;
                case SDLK_RIGHT:
                    if (en_mouvement)
                    {
                        buffered_dx = 0;
                        buffered_dy = 1;
                        buffer_actif = 1;
                    }
                    break;
                case SDLK_UP:
                    if (en_mouvement)
                    {
                        buffered_dx = -1;
                        buffered_dy = 0;
                        buffer_actif = 1;
                    }
                    break;
                case SDLK_DOWN:
                    if (en_mouvement)
                    {
                        buffered_dx = 1;
                        buffered_dy = 0;
                        buffer_actif = 1;
                    }
                    break;
                }
            }
            if (attaque_en_cours)
            {
                dx = dy = 0;
            }
        }
        now = SDL_GetTicks();

        if (!en_mouvement)
        {

            // Lire état des touches pour mouvement fluide
            const Uint8 *keys = SDL_GetKeyboardState(NULL);
            dx = dy = 0;

            if (keys[SDL_SCANCODE_LEFT])
                dy = -1;
            else if (keys[SDL_SCANCODE_RIGHT])
                dy = 1;
            else if (keys[SDL_SCANCODE_UP])
                dx = -1;
            else if (keys[SDL_SCANCODE_DOWN])
                dx = 1;

            if (dx != 0 || dy != 0)
            {
                int x = noeud_joueur / WIDTH;
                int y = noeud_joueur % WIDTH;
                int nx = x + dx;
                int ny = y + dy;

                if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH)
                {
                    int voisin = nx * WIDTH + ny;

                    for (int i = 0; i < nb_ar; i++)
                    {
                        int a = aretes[i].x1 * WIDTH + aretes[i].y1;
                        int b = aretes[i].x2 * WIDTH + aretes[i].y2;
                        if (dy == -1)
                            orientation = -1; // gauche
                        else if (dy == 1)
                            orientation = 1;
                        if ((a == noeud_joueur && b == voisin) || (a == voisin && b == noeud_joueur))
                        {
                            en_mouvement = 1;
                            temps_debut_mouvement = now;
                            start_x_pixel = joueur_x * TILE_SIZE;
                            start_y_pixel = joueur_y * TILE_SIZE;
                            cible_x = ny;
                            cible_y = nx;
                            target_x_pixel = cible_x * TILE_SIZE;
                            target_y_pixel = cible_y * TILE_SIZE;
                            break;
                        }
                    }
                }
            }
        }

        // Animation déplacement
        if (en_mouvement)
        {
            float t = (float)(now - temps_debut_mouvement) / DUREE_ANIMATION;
            if (t >= 1.0f)
            {
                if (!annulation_mouvement)
                {
                    joueur_x = cible_x;
                    joueur_y = cible_y;
                    noeud_joueur = (int)joueur_y * WIDTH + (int)joueur_x;
                }

                annulation_mouvement = 0;
                en_mouvement = 0;
                last_move_time = now;

                for (int i = 0; i < NUM_COINS; ++i)
                {
                    if (coins[i].alive &&
                        coins[i].cx == (int)joueur_x &&
                        coins[i].cy == (int)joueur_y)
                    {
                        coins[i].alive = 0; // plus affichée
                        coins_collected++;  // on ramasse

                        /* alloue un slot d'anim pickup */
                        for (int k = 0; k < NUM_COINS; ++k)
                        {
                            if (!pickup_active[k])
                            {
                                pickup_px[k] = coins[i].cx;
                                pickup_py[k] = coins[i].cy;
                                pickup_frame[k] = 0;
                                pickup_active[k] = 1;
                                /* tu peux incrémenter le score ici */
                                break;
                            }
                        }
                        break; // une seule pièce par case
                    }
                }

                if (buffer_actif)
                {
                    buffer_actif = 0;

                    if (buffered_dy == -1)
                        orientation = -1;
                    else if (buffered_dy == 1)
                        orientation = 1;

                    en_mouvement = 1;
                    int x = noeud_joueur / WIDTH;
                    int y = noeud_joueur % WIDTH;
                    int nx = x + buffered_dx;
                    int ny = y + buffered_dy;

                    if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH)
                    {
                        int voisin = nx * WIDTH + ny;

                        for (int i = 0; i < nb_ar; i++)
                        {
                            int a = aretes[i].x1 * WIDTH + aretes[i].y1;
                            int b = aretes[i].x2 * WIDTH + aretes[i].y2;
                            if ((a == noeud_joueur && b == voisin) || (a == voisin && b == noeud_joueur))
                            {
                                en_mouvement = 1;
                                temps_debut_mouvement = now;
                                start_x_pixel = joueur_x * TILE_SIZE;
                                start_y_pixel = joueur_y * TILE_SIZE;
                                cible_x = ny;
                                cible_y = nx;
                                target_x_pixel = cible_x * TILE_SIZE;
                                target_y_pixel = cible_y * TILE_SIZE;
                                break;
                            }
                        }
                    }
                }
            }

            x_affiche = start_x_pixel + (target_x_pixel - start_x_pixel) * t;
            y_affiche = start_y_pixel + (target_y_pixel - start_y_pixel) * t;
        }
        else
        {
            x_affiche = joueur_x * TILE_SIZE;
            y_affiche = joueur_y * TILE_SIZE;
        }

        // Animation sprite
        if (now > last_frame_time + ANIMATION_SPEED)
        {
            current_frame = (current_frame + 1) % FRAME_COUNT;
            last_frame_time = now;
        }

        static Uint32 last_pickup_tick = 0;
        if (now - last_pickup_tick >= PICKUP_DELAY)
        {
            last_pickup_tick = now;
            for (int k = 0; k < NUM_COINS; ++k)
            {
                if (pickup_active[k])
                {
                    pickup_frame[k]++;
                    if (pickup_frame[k] >= 6) // 6 frames = fini
                        pickup_active[k] = 0;
                }
            }
        }

        // Rendu
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderClear(renderer);
        afficher_labyrinthe(renderer, tileset, matrice);
        afficher_joueur(renderer, joueur_texture, x_affiche, y_affiche, current_frame, orientation);

        if (attaque_en_cours)
        {
            Uint32 t = now - debut_attaque;
            if (t >= ATTACK_DURATION_MS)
            {
                attaque_en_cours = 0; /* fin d’anim */
            }
            else
            {
                int f = (t * ATTACK_FRAME_COUNT) / ATTACK_DURATION_MS;
                if (f >= ATTACK_FRAME_COUNT)
                    f = ATTACK_FRAME_COUNT - 1;

                SDL_Rect src = {f * ATTACK_FRAME_W, 0,
                                ATTACK_FRAME_W, ATTACK_FRAME_H};

                int offset_x = atk_dx * TILE_SIZE;
                int offset_y = atk_dy * TILE_SIZE;
                SDL_Rect dst = {(int)x_affiche + offset_x,
                                (int)y_affiche + offset_y,
                                TILE_SIZE, TILE_SIZE};

                SDL_RenderCopyEx(renderer, attack_texture,
                                 &src, &dst,
                                 atk_angle, NULL, atk_flip);
            }
        }

        Uint32 currentTime = SDL_GetTicks();
        if (currentTime > lastTime_pieces + animDelay_pieces)
        {
            frame_pieces = (frame_pieces + 1) % numFrames;
            lastTime_pieces = currentTime;
        }

        for (int i = 0; i < NUM_COINS; ++i)
        {
            if (coins[i].alive)
            {
                int coin_size = TILE_SIZE / 3;            // 32 px si TILE_SIZE = 96
                int offset = (TILE_SIZE - coin_size) / 2; // MOITIÉ de l’espace libre

                int x = coins[i].cx * TILE_SIZE + offset;
                int y = coins[i].cy * TILE_SIZE + offset;

                SDL_Rect destRect = {x, y, coin_size, coin_size};
                SDL_RenderCopy(renderer, coinTexture, &srcRects[frame_pieces], &destRect);
            }
        }

        for (int k = 0; k < NUM_COINS; ++k)
        {
            if (!pickup_active[k])
                continue;

            int coin_size = TILE_SIZE / 3;
            int offset = (TILE_SIZE - coin_size) / 2;

            int x = pickup_px[k] * TILE_SIZE + offset;
            int y = pickup_py[k] * TILE_SIZE + offset;

            SDL_Rect dest = {x, y, coin_size, coin_size};
            SDL_RenderCopy(renderer,
                           pickupTexture,
                           &pickupSrc[pickup_frame[k]],
                           &dest);
        }

        int hud_size = 24; // 24 px × 24 px ‑ ajustable
        SDL_Rect hudCoin = {10, 10, hud_size, hud_size};

        SDL_RenderCopy(renderer,
                       coinTexture,
                       &srcRects[frame_pieces], // même frame_pieces que les pièces
                       &hudCoin);

        char txt[32];
        snprintf(txt, sizeof txt, "%d", coins_collected);

        /* couleur blanche */
        SDL_Color white = {255, 255, 255, 255};

        /* on rend le texte à chaque frame (simple, suffisant ici) */
        SDL_Surface *surf = TTF_RenderText_Blended(font, txt, white);
        SDL_Texture *tex = SDL_CreateTextureFromSurface(renderer, surf);

        int tw = surf->w, th = surf->h;
        SDL_FreeSurface(surf);

        int spacing = 4; // ecart entre texte et pieces
        SDL_Rect dst = {10 + hud_size + spacing, 10, tw, th};
        SDL_RenderCopy(renderer, tex, NULL, &dst);
        SDL_DestroyTexture(tex);

        SDL_RenderPresent(renderer);
    }

    // Nettoyage
    SDL_DestroyTexture(joueur_texture);
    SDL_DestroyTexture(tileset);
    SDL_DestroyTexture(attack_texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_CloseFont(font);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();

    return 0;
}
