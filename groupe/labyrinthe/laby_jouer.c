#include "../parcours/a_star.h"
#include "../parcours/bfs.h"
#include "../parcours/dijkstra.h"
#include "../parcours/fisher-yate.h"
#include "../parcours/algo2.h"
#include "afficher_laby.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

#define PLAYER_SIZE (TILE_SIZE * 3 / 4)

#define BIRD_FRAME_WIDTH 16
#define BIRD_FRAME_HEIGHT 16
#define BIRD_FRAME_COUNT 2
#define BIRD_ANIM_SPEED 500
#define BIRD_FLY_CHANCE 20000
#define BIRD_SPEED 0.2f

#define FANTOME_WIDTH 32
#define FANTOME_HEIGHT 32
#define FANTOME_SCALE 2
#define NB_FRAMES 8

#define CLOUD_HEIGHT 45
#define CLOUD_WIDTH 100
#define CLOUD_SCALE 2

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

float bird_x, bird_y;
float bird_dx, bird_dy;
int bird_node;
int bird_flying = 0;
int bird_current_frame = 0;
int bird_direction = 0;
Uint32 bird_last_frame_time = 0;
int bird_landed = 1;
Uint32 bird_disappear_time = 0; // disparition
Uint32 bird_land_time = 0;
int bird_waiting_respawn = 0;

typedef struct
{
    float cloud_x, cloud_y;
    float cloud_speed;
} Cloud;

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

void afficher_nuage(SDL_Renderer *renderer, SDL_Texture *texture,
                    int frame, const Cloud *nuage)
{
    // la frame correspond à la ligne verticale
    SDL_Rect src = {
        0,                    // colonne 0
        frame * CLOUD_HEIGHT, // ligne verticale selon frame
        CLOUD_WIDTH,
        CLOUD_HEIGHT};

    int width = CLOUD_WIDTH * CLOUD_SCALE;
    int height = CLOUD_HEIGHT * CLOUD_SCALE;

    int offset_x = (TILE_SIZE - width) / 2;
    int offset_y = (TILE_SIZE - height) / 2;

    SDL_Rect dst = {
        (int)(nuage->cloud_x) + offset_x,
        nuage->cloud_y * TILE_SIZE + offset_y,
        width,
        height};

    SDL_RenderCopy(renderer, texture, &src, &dst);
}

void update_nuage(Cloud *nuage, float delta_time, int screen_width_pixels)
{
    nuage->cloud_x += nuage->cloud_speed * delta_time * 100; // multiplier par 100 pour vitesse visible
    if (nuage->cloud_x > screen_width_pixels)
    {
        nuage->cloud_x = -50; // revient à gauche hors écran
    }
}

void afficher_joueur(SDL_Renderer *renderer, SDL_Texture *texture,
                     float x, float y, int frame, int orientation)
{
    SDL_Rect src = {frame * FRAME_WIDTH, 0, FRAME_WIDTH, FRAME_HEIGHT};

    /* centre le sprite réduit dans la case */
    int offset = (TILE_SIZE - PLAYER_SIZE) / 2;
    SDL_Rect dst = {(int)x + offset, (int)y + offset,
                    PLAYER_SIZE, PLAYER_SIZE};

    SDL_RendererFlip flip = (orientation == -1)
                                ? SDL_FLIP_HORIZONTAL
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

void init_bird_position()
{
    int border = rand() % 4;
    switch (border)
    {
    case 0:
        bird_x = 0;
        bird_y = (rand() % HEIGHT) * TILE_SIZE; // random case, puis * taille case
        break;
    case 1:
        bird_x = (WIDTH - 1) * TILE_SIZE;
        bird_y = (rand() % HEIGHT) * TILE_SIZE;
        break;
    case 2:
        bird_x = (rand() % WIDTH) * TILE_SIZE;
        bird_y = 0;
        break;
    case 3:
        bird_x = (rand() % WIDTH) * TILE_SIZE;
        bird_y = (HEIGHT - 1) * TILE_SIZE;
        break;
    }

    int case_x = bird_x / TILE_SIZE;
    int case_y = bird_y / TILE_SIZE;
    bird_node = case_y * WIDTH + case_x;

    bird_dx = 0;
    bird_dy = 0;
    bird_flying = 0;
    bird_current_frame = 0;
    bird_last_frame_time = SDL_GetTicks();
}

void bird_fly_to_random_point()
{
    int dest_x = (rand() % WIDTH) * TILE_SIZE; // générer coordonnée alignée à la grille
    int dest_y = (rand() % HEIGHT) * TILE_SIZE;

    float dx = dest_x - bird_x;
    float dy = dest_y - bird_y;
    float distance = sqrtf(dx * dx + dy * dy);

    bird_dx = dx / distance * BIRD_SPEED;
    bird_dy = dy / distance * BIRD_SPEED;

    // Conversion pixels -> cases
    int case_x = bird_x / TILE_SIZE;
    int case_y = bird_y / TILE_SIZE;
    bird_node = case_y * WIDTH + case_x;

    bird_flying = 1;

    // Déterminer direction de vol
    float angle = fabsf(dx) / (fabsf(dy) + 0.0001f); // éviter div par zéro
    if (angle < 0.5f)
        bird_direction = 0; // vertical
    else if (angle > 2.0f)
        bird_direction = 1; // horizontal
    else
        bird_direction = 2; // diagonal
}

void afficher_bird(SDL_Renderer *renderer, SDL_Texture *texture)
{
    Uint32 current_time = SDL_GetTicks();
    if (current_time - bird_last_frame_time > BIRD_ANIM_SPEED)
    {
        bird_current_frame = (bird_current_frame + 1) % BIRD_FRAME_COUNT;
        bird_last_frame_time = current_time;
    }

    // Ligne à utiliser : 0 si posé, 1 si en vol
    int anim_row = bird_flying ? 1 : 0;

    SDL_Rect src = {
        bird_current_frame * BIRD_FRAME_WIDTH,
        anim_row * BIRD_FRAME_HEIGHT,
        BIRD_FRAME_WIDTH,
        BIRD_FRAME_HEIGHT};
    // taille affiché
    int display_width = TILE_SIZE * 0.4;
    int display_height = TILE_SIZE * 0.4;

    SDL_Rect dest = {
        (int)(bird_x + TILE_SIZE / 2 - display_width / 2), // Centrage
        (int)(bird_y + TILE_SIZE / 2 - display_height / 2),
        display_width,
        display_height};

    // flip selon pos
    SDL_RendererFlip flip = SDL_FLIP_NONE;
    if (bird_flying && bird_dx > 0)
    {
        flip = SDL_FLIP_HORIZONTAL;
    }

    SDL_RenderCopyEx(renderer, texture, &src, &dest, 0, NULL, flip);
}

void afficher_fantome(SDL_Renderer *renderer, SDL_Texture *texture,
                      int frame, int tile_x, int tile_y)
{
    SDL_Rect src = {frame * FANTOME_WIDTH, 3 * FANTOME_HEIGHT, FANTOME_WIDTH, FANTOME_HEIGHT};

    // Calcul des dimensions agrandies
    int width = FANTOME_WIDTH * FANTOME_SCALE;
    int height = FANTOME_HEIGHT * FANTOME_SCALE;

    // Centrer le fantôme dans la tuile
    int offset_x = (TILE_SIZE - width) / 2;
    int offset_y = (TILE_SIZE - height) / 2;

    SDL_Rect dst = {
        tile_x * TILE_SIZE + offset_x,
        tile_y * TILE_SIZE + offset_y,
        width,
        height};

    SDL_RenderCopy(renderer, texture, &src, &dst);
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

    float fantome_x, fantome_y;

    // Génération du labyrinthe
    remplir_matrice(matrice);
    crea_laby(laby, aretes, &nb_ar, matrice, &numero_case_sortie, 1, 0.4, &num_sortie_text_x, &num_sortie_text_y);

    joueur_x = (float)(noeud_joueur % WIDTH);
    joueur_y = (float)(noeud_joueur / WIDTH);
    cible_x = joueur_x;
    cible_y = joueur_y;

    fantome_x = joueur_x;
    fantome_y = joueur_y;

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

    TTF_Font *font = TTF_OpenFont("PixelOperator8-Bold.ttf", 28);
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
                                          800, 800,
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

    SDL_Texture *bird_texture = IMG_LoadTexture(renderer, "BirdSprite.png"); // ou le bon chemin vers l'image
    if (!bird_texture)
    {
        SDL_Log("Erreur chargement bird_texture : %s", SDL_GetError());
    }

    SDL_Texture *fantome_texture = IMG_LoadTexture(renderer, "fantome.png");
    if (!fantome_texture)
    {
        SDL_Log("Erreur chargement fantome : %s", SDL_GetError());
    }

    SDL_Texture *texture_clouds = IMG_LoadTexture(renderer, "cloud_spritesheet.png");
    if (!texture_clouds)
    {
        SDL_Log("Erreur chargement cloud : %s", SDL_GetError());
    }

    SDL_Rect fantome_frames[NB_FRAMES];
    for (int i = 0; i < NB_FRAMES; ++i)
    {
        fantome_frames[i].x = i * FANTOME_WIDTH;
        fantome_frames[i].y = 3 * FANTOME_HEIGHT; // ligne 4 -> index 3 sprites cools
        fantome_frames[i].w = FANTOME_WIDTH;
        fantome_frames[i].h = FANTOME_HEIGHT;
    }

    Cloud nuages[3];
    for (int i = 0; i < 3; i++)
    {
        nuages[i].cloud_x = (float)(rand() % (WIDTH));  // position x aléatoire entre 0 et WIDTH-1
        nuages[i].cloud_x = (float)(rand() % (HEIGHT)); // ligne ou hauteur, comme avant
        nuages[i].cloud_speed = 0.02f + i * 0.01f;      // vitesse différente pour chaque nuage (exemple)
    }

    SDL_Rect dest_fantome;
    dest_fantome.x = fantome_x * TILE_SIZE + (TILE_SIZE - FANTOME_WIDTH) / 2;
    dest_fantome.y = fantome_y * TILE_SIZE + (TILE_SIZE - FANTOME_HEIGHT) / 2;

    dest_fantome.w = FANTOME_WIDTH * FANTOME_SCALE;
    dest_fantome.h = FANTOME_HEIGHT * FANTOME_SCALE;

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

    int frame_fantome = 0;
    Uint32 lastTime_fantome = SDL_GetTicks();
    Uint32 animDelay_fantome = 100;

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

    int chemin_fantome[HEIGHT * WIDTH * 2];
    int taille_chemin_fantome = 0;
    int index_chemin_fantome = 1; // commence à 1 car 0 = position actuelle
    int labyInt1D[MAX_SIZE * MAX_SIZE];
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            labyInt1D[i * WIDTH + j] = matrice[i][j];
        }
    }
    algo2(labyInt1D, WIDTH, HEIGHT, joueur_x, joueur_y, num_sortie_text_x, num_sortie_text_y,
          chemin_fantome, &taille_chemin_fantome);

    Uint32 last_move_fantome = 0;
    Uint32 delay_fantome = 500; // tps entre chaque deplacement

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
            if (e.type == SDL_KEYDOWN)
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
        int nb_points = taille_chemin_fantome;

        if (nb_points > 0 && now - last_move_fantome >= delay_fantome)
        {
            if (index_chemin_fantome < nb_points)
            {
                int next_y = chemin_fantome[index_chemin_fantome] / WIDTH; // y
                int next_x = chemin_fantome[index_chemin_fantome] % WIDTH; // x

                fantome_x = next_x;
                fantome_y = next_y;

                index_chemin_fantome++;
                last_move_fantome = now;
            }
        }

        if (bird_flying)
        {
            bird_x += bird_dx;
            bird_y += bird_dy;

            // Vérifie s’il sort de l'écran
            if (bird_x < -TILE_SIZE || bird_x > WIDTH * TILE_SIZE ||
                bird_y < -TILE_SIZE || bird_y > HEIGHT * TILE_SIZE)
            {
                bird_flying = 0;
                bird_landed = 0;
                bird_waiting_respawn = 1;
                bird_disappear_time = now;
            }
        }
        else if (bird_waiting_respawn)
        {
            // Après 8 secondes d’attente
            if (now - bird_disappear_time >= 8000)
            {
                bird_waiting_respawn = 0;
                bird_landed = 1;
                bird_land_time = now;

                // Choisit un bord et place l’oiseau dessus
                int bord = rand() % 4;
                switch (bord)
                {
                case 0: // haut
                    bird_x = (rand() % WIDTH) * TILE_SIZE;
                    bird_y = 0;
                    break;
                case 1: // bas
                    bird_x = (rand() % WIDTH) * TILE_SIZE;
                    bird_y = (HEIGHT - 1) * TILE_SIZE;
                    break;
                case 2: // gauche
                    bird_x = 0;
                    bird_y = (rand() % HEIGHT) * TILE_SIZE;
                    break;
                case 3: // droite
                    bird_x = (WIDTH - 1) * TILE_SIZE;
                    bird_y = (rand() % HEIGHT) * TILE_SIZE;
                    break;
                }

                int case_x = bird_x / TILE_SIZE;
                int case_y = bird_y / TILE_SIZE;
                bird_node = case_y * WIDTH + case_x;
            }
        }
        else if (bird_landed)
        {
            // Reste posé pendant 5 à 10 secondes
            if (now - bird_land_time >= (5000 + rand() % 5000))
            {
                bird_landed = 0;
                bird_fly_to_random_point(); // redécolle
            }
        }
        else
        {
            // Chance qu’il décolle tout seul
            if (rand() % BIRD_FLY_CHANCE == 0)
            {
                bird_fly_to_random_point();
            }
        }

        if (SDL_GetTicks() - lastTime_fantome >= animDelay_fantome)
        {
            frame_fantome = (frame_fantome + 1) % NB_FRAMES;
            lastTime_fantome = SDL_GetTicks();
        }

        float delta_time = 0.016f; // 16ms typiquement (60fps)
        for (int i = 0; i < 3; i++)
        {
            update_nuage(&nuages[i], delta_time, WIDTH * TILE_SIZE);
            afficher_nuage(renderer, texture_clouds, i + 1, &nuages[i]); // frame = i+1 par exemple
        }

        if (!en_mouvement)
        {

            // listes des touches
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

        if (bird_node == noeud_joueur && bird_landed == 1)
        {
            bird_landed = 0;
            bird_fly_to_random_point(); // redécolle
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
        afficher_bird(renderer, bird_texture);
        afficher_fantome(renderer, fantome_texture, frame_fantome, fantome_x, fantome_y);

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
                int coin_size = TILE_SIZE / 4;            // 32 px si TILE_SIZE = 96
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

        for (int i = 0; i < 3; i++)
        {
            update_nuage(&nuages[i], delta_time, WIDTH * TILE_SIZE);
            afficher_nuage(renderer, texture_clouds, i + 1, &nuages[i]); // frame = i+1 par exemple
        }

        SDL_RenderPresent(renderer);
    }

    // Nettoyage
    SDL_DestroyTexture(joueur_texture);
    SDL_DestroyTexture(tileset);
    SDL_DestroyTexture(attack_texture);
    SDL_DestroyTexture(bird_texture);
    SDL_DestroyTexture(texture_clouds);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_CloseFont(font);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();

    return 0;
}
