#include "../parcours/a_star.h"
#include "../parcours/bfs.h"
#include "../parcours/dijkstra.h"
#include "../parcours/fisher-yate.h"
#include "../parcours/algo2.h"
#include "../parcours/algo1.h"
#include "afficher_laby.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "laby_jouer.h"

int main()
{

    srand(time(NULL));
    Point J;

    Point E;
    const int dx_algo1[] = {1, 0, -1, 0};
    const int dy_algo1[] = {0, 1, 0, -1};
    const int directionValues[] = {4, 2, 1, 8};

    // Position du joueur
    float joueur_x,
        joueur_y, cible_x, cible_y;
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
    float gobelin_x, gobelin_y;

    do
    {
        gobelin_x = rand() % WIDTH;
        gobelin_y = rand() % HEIGHT;
    } while (gobelin_x == joueur_x && gobelin_y == joueur_y);

    int fantome_en_mouvement = 0;
    Uint32 fantome_move_start = 0;

    float f_start_px, f_start_py;   /* position pixel au départ */
    float f_target_px, f_target_py; /* position pixel d’arrivée */

    float f_target_x, f_target_y;

    float gobelin_target_x, gobelin_target_y;

    // Génération du labyrinthe
    remplir_matrice(matrice);
    crea_laby(laby, aretes, &nb_ar, matrice, &numero_case_sortie, 1, 0.1, &num_sortie_text_x, &num_sortie_text_y);

    joueur_x = (float)(noeud_joueur % WIDTH);
    joueur_y = (float)(noeud_joueur / WIDTH);
    cible_x = joueur_x;
    cible_y = joueur_y;

    fantome_x = joueur_x;
    fantome_y = joueur_y;

    float sortie_x = (float)(numero_case_sortie % WIDTH);
    float sortie_y = (float)(numero_case_sortie / WIDTH);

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

    int indice_chemin_gobelin;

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

    TTF_Font *font_victoire = TTF_OpenFont("PixelOperator8-Bold.ttf", 72);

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

    SDL_Texture *echelle_texture = IMG_LoadTexture(renderer, "ladder.png");
    if (!echelle_texture)
    {
        SDL_Log("Erreur chargement texture échelle : %s", SDL_GetError());
    }

    // spritesheet (ligne 4, colonne 10)
    SDL_Rect src_echelle;
    src_echelle.x = 9 * TILE_SIZE_LADDER;
    src_echelle.y = 3 * TILE_SIZE_LADDER;
    src_echelle.w = TILE_SIZE_LADDER;
    src_echelle.h = TILE_SIZE_LADDER;

    int ladder_display_size = 64;

    SDL_Rect dest_echelle;
    dest_echelle.x = (sortie_x)*TILE_SIZE + (TILE_SIZE - ladder_display_size) / 2;
    dest_echelle.y = (sortie_y)*TILE_SIZE + (TILE_SIZE - ladder_display_size) / 2;
    dest_echelle.w = ladder_display_size;
    dest_echelle.h = ladder_display_size;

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

    SDL_Texture *texture_gobelin = IMG_LoadTexture(renderer, "gobelin.png");
    if (!texture_clouds)
    {
        SDL_Log("Erreur chargement gobelin : %s", SDL_GetError());
    }

    Cloud nuages[4];
    for (int i = 0; i < 4; i++)
    {
        nuages[i].cloud_x = (float)(rand() % (WIDTH)); // position x aléatoire entre 0 et WIDTH
        nuages[i].cloud_y = (float)(rand() % (HEIGHT));
        nuages[i].cloud_speed = 0.002f + i * 5 * 0.001f; // vitesse différente pour chaque nuage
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

    int frame_fantome = 0;
    Uint32 lastTime_fantome = SDL_GetTicks();
    Uint32 animDelay_fantome = 100;

    int frame_gobelin = 0;
    Uint32 lastTime_gobelin = SDL_GetTicks();
    Uint32 animDelay_gobelin = 100;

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
    int taille_chemin_ennemi;
    int chemin_gobelin[HEIGHT * WIDTH * 2];
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            labyInt1D[i * WIDTH + j] = matrice[i][j];
        }
    }
    algo2(labyInt1D, WIDTH, HEIGHT, joueur_x, joueur_y, sortie_y, sortie_x,
          chemin_fantome, &taille_chemin_fantome);

    Uint32 last_move_fantome = 0;
    Uint32 delay_fantome = 0; // tps entre chaque deplacement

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

        if (!fantome_en_mouvement && index_chemin_fantome < nb_points // il reste une case a suivre
            && now - last_move_fantome >= delay_fantome)
        {
            // next case
            int next_y = chemin_fantome[index_chemin_fantome] / WIDTH;
            int next_x = chemin_fantome[index_chemin_fantome] % WIDTH;

            // anim
            fantome_en_mouvement = 1;
            fantome_move_start = now;

            f_start_px = fantome_x * TILE_SIZE;
            f_start_py = fantome_y * TILE_SIZE;

            f_target_x = next_x;
            f_target_y = next_y;
            f_target_px = f_target_x * TILE_SIZE;
            f_target_py = f_target_y * TILE_SIZE;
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
        for (int i = 0; i < 4; i++)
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

        float f_px, f_py; /* position P I X E L à afficher */

        if (fantome_en_mouvement)
        {
            float tf = (float)(now - fantome_move_start) / FANTOME_MOVE_DURATION;
            if (tf >= 1.f)
            {
                int frame_fantome = (SDL_GetTicks() / 100) % NB_FRAMES;
                tf = 1.f;
                fantome_en_mouvement = 0;
                last_move_fantome = now;
                fantome_x = f_target_x; // case reel atteinte
                fantome_y = f_target_y;
                index_chemin_fantome++; // on avance
            }
            f_px = f_start_px + (f_target_px - f_start_px) * tf;
            f_py = f_start_py + (f_target_py - f_start_py) * tf;
        }
        else
        {
            f_px = fantome_x * TILE_SIZE;
            f_py = fantome_y * TILE_SIZE;
        }

        E.x = gobelin_x;
        E.y = gobelin_y;

        J.x = joueur_x;
        J.y = joueur_y;

        indice_chemin_gobelin = 0;

        algo1(labyInt1D, (int *)matrice, E, J, dx_algo1, dy_algo1,
              directionValues, chemin_gobelin, &taille_chemin_ennemi);

        if (taille_chemin_ennemi > 0 && indice_chemin_gobelin < taille_chemin_ennemi)
        {
            int noeud = chemin_gobelin[indice_chemin_gobelin];
            gobelin_x = (float)(noeud % WIDTH);
            gobelin_y = (float)(noeud / WIDTH);
            indice_chemin_gobelin++;
        }

        if ((int)joueur_x == (int)sortie_x && (int)joueur_y == (int)sortie_y)
        {
            afficher_ecran_victoire(renderer, font_victoire);
            SDL_Delay(3000); // Attend 3 secondes pour laisser le joueur voir l'écran
            quit = 1;        // Quitte ensuite le jeu
        }

        if ((int)fantome_x == (int)sortie_x && (int)fantome_y == (int)sortie_y)
        {
            afficher_ecran_defaite(renderer, font_victoire);
            SDL_Delay(3000); // Attend 3 secondes pour laisser le joueur voir l'écran
            quit = 1;        // Quitte ensuite le jeu
        }

        // Rendu
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderClear(renderer);
        afficher_labyrinthe(renderer, tileset, matrice);
        afficher_joueur(renderer, joueur_texture, x_affiche, y_affiche, current_frame, orientation);
        afficher_bird(renderer, bird_texture);
        afficher_fantome(renderer, fantome_texture, frame_fantome,
                         f_px, f_py);
        afficher_gobelin(renderer, texture_gobelin, frame_gobelin,
                         gobelin_x * TILE_SIZE, gobelin_y * TILE_SIZE);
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
        SDL_RenderCopy(renderer, echelle_texture, &src_echelle, &dest_echelle);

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

        for (int i = 0; i < 4; i++)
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
    SDL_DestroyTexture(echelle_texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_CloseFont(font);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();

    return 0;
}
