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

void afficher_aretes(arete *arretes, int nb_ar)
{
    printf("Liste des arêtes (%d) :\n", nb_ar);
    for (int i = 0; i < nb_ar; i++)
    {
        printf("Arête %d : (%d, %d) <-> (%d, %d), poids = %d\n", i, arretes[i].x1,
               arretes[i].y1, arretes[i].x2, arretes[i].y2, arretes[i].weight);
    }
}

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

void afficher_distances(SDL_Renderer *renderer, TTF_Font *font, int *distances,
                        int distance_max)
{
    SDL_Rect dest;
    char buffer[8];

    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            int d = distances[y * WIDTH + x];
            snprintf(buffer, sizeof(buffer), "%d", d);

            SDL_Color color = get_gradient_color(d, distance_max);
            SDL_Surface *textSurface = TTF_RenderText_Blended(font, buffer, color);
            if (!textSurface)
                continue;

            SDL_Texture *textTexture =
                SDL_CreateTextureFromSurface(renderer, textSurface);
            dest.w = textSurface->w;
            dest.h = textSurface->h;
            dest.x = x * TILE_SIZE + (TILE_SIZE - dest.w) / 2;
            dest.y = y * TILE_SIZE + (TILE_SIZE - dest.h) / 2;

            SDL_RenderCopy(renderer, textTexture, NULL, &dest);
            SDL_FreeSurface(textSurface);
            SDL_DestroyTexture(textTexture);
        }
    }
}

void dessiner_ligne_large(SDL_Renderer *renderer, int x1, int y1, int x2,
                          int y2,
                          int largeur)
{ // Pour faire des lignes larges
    for (int i = -largeur / 2; i <= largeur / 2; i++)
    {
        if (abs(y2 - y1) > abs(x2 - x1))
        {
            // Ligne verticale
            SDL_RenderDrawLine(renderer, x1 + i, y1, x2 + i, y2);
        }
        else
        {
            // Ligne horizontale
            SDL_RenderDrawLine(renderer, x1, y1 + i, x2, y2 + i);
        }
    }
}

void afficher_chemin(SDL_Renderer *renderer, int *chemin, int taille_chemin)
{
    SDL_SetRenderDrawColor(renderer, 255, 0, 0,
                           255); // Rouge (on peut changer si jms)

    for (int i = 0; i < taille_chemin - 1; i++)
    {
        int node1 = chemin[i];
        int node2 = chemin[i + 1];

        int x1 = (node1 % WIDTH) * TILE_SIZE + TILE_SIZE / 2;
        int y1 = (node1 / WIDTH) * TILE_SIZE + TILE_SIZE / 2;
        int x2 = (node2 % WIDTH) * TILE_SIZE + TILE_SIZE / 2;
        int y2 = (node2 / WIDTH) * TILE_SIZE + TILE_SIZE / 2;

        dessiner_ligne_large(renderer, x1, y1, x2, y2, 6);
    }
}

void afficher_joueur(SDL_Renderer *renderer, SDL_Texture *joueur_texture,
                     float x_pixel, float y_pixel, int current_frame)
{
    SDL_Rect src = {current_frame * FRAME_WIDTH, 0, FRAME_WIDTH, FRAME_HEIGHT};
    SDL_Rect dest = {(int)x_pixel, (int)y_pixel - 7, TILE_SIZE, TILE_SIZE};
    SDL_RenderCopy(renderer, joueur_texture, &src, &dest);
}

int main()
{
    srand(time(NULL));
    float x_affiche = 0;
    float y_affiche = 0;
    float start_x_pixel = 0;
    float start_y_pixel = 0;
    float target_x_pixel = 0;
    float target_y_pixel = 0;

    arete aretes[HEIGHT * WIDTH * 2];
    int nb_ar = 0;
    int matrice[WIDTH][HEIGHT];
    char laby[2 * HEIGHT + 1][2 * WIDTH + 1];
    int numero_case_sortie;
    int affichage_distances = 0;
    int affichage_chemin = 0;
    int mode;

    int current_frame = 0;
    Uint32 last_frame_time = 0;

    Uint32 last_move_time = SDL_GetTicks();
    const Uint32 MOVE_DELAY = 250; // délais en ms entre chaque déplacement
    int indice_pas = 0;

    int noeud_joueur = (HEIGHT / 2) * WIDTH + (WIDTH / 2) - 1;
    ; // Position du joueur (au milieu du labyrinthe)
    remplir_matrice(matrice);
    crea_laby(laby, aretes, &nb_ar, matrice, &numero_case_sortie, 1, 0.4);
    float joueur_x = (float)(noeud_joueur % WIDTH);
    float joueur_y = (float)(noeud_joueur / WIDTH);
    float cible_x = joueur_x;
    float cible_y = joueur_y;
    printf("%d\n", nb_ar);
    afficher_matrice(matrice);
    printf("Labyrinthe :\n");
    printlaby(laby);

    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);
    TTF_Init();

    TTF_Font *font = TTF_OpenFont("KRUNCH.ttf", 32);
    if (!font)
    {
        printf("Erreur chargement police : %s\n", TTF_GetError());
        exit(1);
    }

    int en_mouvement = 0;
    Uint32 temps_debut_mouvement = 0;
    const Uint32 DUREE_ANIMATION = 150;

    SDL_Window *window = SDL_CreateWindow(
        "Labyrinthe", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WIDTH * TILE_SIZE, HEIGHT * TILE_SIZE, 0);
    SDL_Renderer *renderer =
        SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    SDL_Texture *tileset = charger_textures(renderer, "Tileset.png");

    SDL_Texture *joueur_texture =
        IMG_LoadTexture(renderer, "sprite_perso/sprites/knight.png");
    if (!joueur_texture)
    {
        printf("Erreur chargement sprite joueur : %s\n", IMG_GetError());
        exit(1);
    }

    SDL_Event e;
    int quit = 0;

    //--- Distances à partir de la sortie ---
    int *distances = bfs_from_laby(aretes, nb_ar, numero_case_sortie);
    int distance_max = 0; // pour pouvoir faire le dégradé
    for (int i = 0; i < WIDTH * HEIGHT; i++)
    {
        if (distances[i] > distance_max)
            distance_max = distances[i];
    }
    if (affichage_distances)
    {
        // Distance des cases à partir de la sortie
        printf("Distances à partir de la sortie :\n");
        for (int i = 0; i < WIDTH; i++)
        {
            for (int j = 0; j < HEIGHT; j++)
            {
                printf("%2d ", distances[i * WIDTH + j]);
            }
            printf("\n");
        }
    }

    //--- Chemin du joueur vers la sortie ---
    int taille_chemin = 0;

    printf("Noeud joueur : %d\n", noeud_joueur);
    printf("Noeud sortie : %d\n", numero_case_sortie);

    int aretes_int[nb_ar][2];
    for (int i = 0; i < nb_ar; i++)
    {
        aretes_int[i][0] = aretes[i].x1 * WIDTH + aretes[i].y1;
        aretes_int[i][1] = aretes[i].x2 * WIDTH + aretes[i].y2;
    }

    int *chemin = chemin_vers_sortie(distances, noeud_joueur, aretes_int, nb_ar,
                                     &taille_chemin);

    int chemin_a_etoile[NMAX];
    int index_chemin_star =
        a_star(aretes, nb_ar, noeud_joueur, numero_case_sortie, manhattan,
               chemin_a_etoile);

    int prec[NMAX];
    int dist[NMAX];
    int chemin_djikstra[NMAX];
    dijkstra(aretes, nb_ar, noeud_joueur, NMAX, prec, dist);
    int index_fin_djikstra = reconstruire_chemin(
        prec, noeud_joueur, numero_case_sortie, chemin_djikstra, NMAX);

    for (int i = 0; i < index_chemin_star; i++)
    {
        printf("%d\n", chemin_a_etoile[i]);
    }

    afficher_aretes(aretes, nb_ar);

    if (affichage_chemin)
    {
        printf("Chemin du joueur vers la sortie :\n");
        for (int i = 0; i < taille_chemin; i++)
        {

            printf("%d ", chemin[i]);
        }
        printf("\n");
    }

    int dx = 0, dy = 0;

    while (!quit)
    {
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT ||
                (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE))
                quit = 1;
            if (e.type == SDL_KEYDOWN)
            {
                if (!en_mouvement) // ← Bloquer les actions si le joueur est en mouvement
                {
                    if (e.key.keysym.sym == SDLK_UP)
                    {
                        dx = -1;
                        dy = 0;
                    }
                    else if (e.key.keysym.sym == SDLK_DOWN)
                    {
                        dx = 1;
                        dy = 0;
                    }
                    else if (e.key.keysym.sym == SDLK_LEFT)
                    {
                        dx = 0;
                        dy = -1;
                    }
                    else if (e.key.keysym.sym == SDLK_RIGHT)
                    {
                        dx = 0;
                        dy = 1;
                    }
                }

                // Ces commandes peuvent rester accessibles même pendant le mouvement
                if (e.key.keysym.sym == SDLK_d)
                {
                    affichage_distances = !affichage_distances;
                }
                else if (e.key.keysym.sym == SDLK_c)
                {
                    affichage_chemin = !affichage_chemin;
                    mode = 1;
                    printf("Chemin BFS :\n");
                    for (int i = 0; i < taille_chemin; i++)
                        printf("%d ", chemin[i]);
                    printf("\n");
                }
                else if (e.key.keysym.sym == SDLK_a)
                {
                    affichage_chemin = !affichage_chemin;
                    mode = 2;
                    printf("Chemin A* :\n");
                    for (int i = 0; i < index_chemin_star; i++)
                        printf("%d ", chemin_a_etoile[i]);
                    printf("\n");
                }
                else if (e.key.keysym.sym == SDLK_j)
                {
                    affichage_chemin = !affichage_chemin;
                    mode = 3;
                    printf("Chemin Dijkstra :\n");
                    for (int i = 0; i < index_fin_djikstra; i++)
                        printf("%d ", chemin_djikstra[i]);
                    printf("\n");
                }
            }
        }
        Uint32 now = SDL_GetTicks();
        if (dx != 0 || dy != 0)
        {
            if (now - last_move_time >= MOVE_DELAY)
            {
                int x = noeud_joueur / WIDTH;
                int y = noeud_joueur % WIDTH;
                int nx = x + dx;
                int ny = y + dy;

                // Vérifier que la case voisine existe
                if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH)
                {
                    int voisin = nx * WIDTH + ny;

                    // Vérifier que l’arête existe entre joueur et voisin
                    for (int i = 0; i < nb_ar; i++)
                    {
                        int a = aretes[i].x1 * WIDTH + aretes[i].y1;
                        int b = aretes[i].x2 * WIDTH + aretes[i].y2;
                        if ((a == noeud_joueur && b == voisin) || (a == voisin && b == noeud_joueur))
                        {
                            en_mouvement = 1;
                            temps_debut_mouvement = now;

                            // Position actuelle en pixels
                            start_x_pixel = joueur_x * TILE_SIZE;
                            start_y_pixel = joueur_y * TILE_SIZE;

                            // Nouvelle position en pixels
                            cible_x = ny; // colonne
                            cible_y = nx; // ligne
                            target_x_pixel = cible_x * TILE_SIZE;
                            target_y_pixel = cible_y * TILE_SIZE;
                            break;
                        }
                    }
                }
                dx = 0;
                dy = 0;
            }
        }
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderClear(renderer);
        afficher_labyrinthe(renderer, tileset, matrice);

        if (affichage_distances)
        {
            afficher_distances(renderer, font, distances, distance_max);
        }

        if (affichage_chemin)
        {
            if (mode == 1)
            {
                afficher_chemin(renderer, chemin, taille_chemin);
            }
            if (mode == 2)
            {
                afficher_chemin(renderer, chemin_a_etoile, index_chemin_star);
            }
            if (mode == 3)
            {
                afficher_chemin(renderer, chemin_djikstra, index_fin_djikstra);
            }
        }

        if (en_mouvement)
        {
            Uint32 temps_ecoule = now - temps_debut_mouvement;
            float t = (float)temps_ecoule / DUREE_ANIMATION;

            if (t >= 1.0f)
            {
                joueur_x = cible_x;
                joueur_y = cible_y;
                noeud_joueur = (int)cible_y * WIDTH + (int)cible_x;
                en_mouvement = 0;
                last_move_time = now;

                x_affiche = joueur_x * TILE_SIZE;
                y_affiche = joueur_y * TILE_SIZE;
            }
            else
            {
                x_affiche = start_x_pixel + (target_x_pixel - start_x_pixel) * t;
                y_affiche = start_y_pixel + (target_y_pixel - start_y_pixel) * t;
            }
        }
        else
        {
            x_affiche = joueur_x * TILE_SIZE;
            y_affiche = joueur_y * TILE_SIZE;
        }

        Uint32 current_time = SDL_GetTicks();
        if (current_time > last_frame_time + ANIMATION_SPEED)
        {
            current_frame = (current_frame + 1) % FRAME_COUNT;
            last_frame_time = current_time;
        }

        afficher_joueur(renderer, joueur_texture, x_affiche, y_affiche, current_frame);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(tileset);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
    TTF_Quit();

    return 0;
}
