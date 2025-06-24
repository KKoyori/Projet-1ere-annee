#include "../parcours/a_star.h"
#include "../parcours/bfs.h"
#include "../parcours/fisher-yate.h"
#include "../parcours/dijkstra.h"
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

#define NORTH 1
#define EAST 2
#define SOUTH 4
#define WEST 8

#define TOP_WALL 1
#define RIGHT_WALL 2
#define BOTTOM_WALL 4
#define LEFT_WALL 3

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
                     float joueur_x, float joueur_y, int current_frame)
{
    SDL_Rect src = {current_frame * FRAME_WIDTH, 0, FRAME_WIDTH, FRAME_HEIGHT};
    SDL_Rect dest = {(int)joueur_x, (int)(joueur_y - 7), TILE_SIZE, TILE_SIZE};
    SDL_RenderCopy(renderer, joueur_texture, &src, &dest);
}

int hasWall(int* grid, int i, int j, int numRows, int numCols, int direction) {
    if (i < 0 || i >= numRows || j < 0 || j >= numCols) return 0;
    return (grid[i * numCols + j] & (1 << direction)) != 0;
}

int canMove(int* grid, int i, int j, int numRows, int numCols, int direction) {
    if (i < 0 || i >= numRows || j < 0 || j >= numCols) return 0;
    int mask;
    switch (direction) {
        case NORTH: mask = TOP_WALL;    break; // haut
        case EAST:  mask = RIGHT_WALL;  break; // droite
        case SOUTH: mask = BOTTOM_WALL; break; // bas
        case WEST:  mask = LEFT_WALL;   break; // gauche
        default:    return 0;
    }
    return (grid[i * numCols + j] & mask) == 0;
}

int posToCellX(float x) {
    return (int)(x / TILE_SIZE);
}
int posToCellY(float y) {
    return (int)(y / TILE_SIZE);
}


int main()
{
    srand(time(NULL));

    arete aretes[HEIGHT * WIDTH * 2];
    int nb_ar = 0;
    int matrice[WIDTH][HEIGHT];
    char laby[2 * HEIGHT + 1][2 * WIDTH + 1];
    int numero_case_sortie;
    int affichage_distances = 0;
    int affichage_chemin = 0;
    int mode;

    float joueur_x = (WIDTH / 2 - 1) * TILE_SIZE;
    float joueur_y = (HEIGHT / 2) * TILE_SIZE;
    float cible_x = joueur_x;
    float cible_y = joueur_y;
    int en_mouvement = 0;

    const float VITESSE = 200.0f;
    int noeud_joueur = (HEIGHT / 2) * WIDTH + (WIDTH / 2) - 1;

    int current_frame = 0;
    Uint32 last_frame_time = SDL_GetTicks();

    remplir_matrice(matrice);
    crea_laby(laby, aretes, &nb_ar, matrice, &numero_case_sortie, 1, 0.4);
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

    SDL_Window *window = SDL_CreateWindow(
        "Labyrinthe", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WIDTH * TILE_SIZE, HEIGHT * TILE_SIZE, 0);
    SDL_Renderer *renderer =
        SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    SDL_Texture *tileset = charger_textures(renderer, "Tileset.png");
    SDL_Texture *joueur_texture = IMG_LoadTexture(renderer, "sprite_perso/sprites/knight.png");
    if (!joueur_texture)
    {
        printf("Erreur chargement sprite joueur : %s\n", IMG_GetError());
        exit(1);
    }

    SDL_Event e;
    int quit = 0;

    // Calcul distances et chemins
    int *distances = bfs_from_laby(aretes, nb_ar, numero_case_sortie);
    int distance_max = 0;
    for (int i = 0; i < WIDTH * HEIGHT; i++)
        if (distances[i] > distance_max)
            distance_max = distances[i];

    int taille_chemin = 0;
    int aretes_int[nb_ar][2];
    for (int i = 0; i < nb_ar; i++)
    {
        aretes_int[i][0] = aretes[i].x1 * WIDTH + aretes[i].y1;
        aretes_int[i][1] = aretes[i].x2 * WIDTH + aretes[i].y2;
    }

    int *chemin = chemin_vers_sortie(distances, noeud_joueur, aretes_int, nb_ar, &taille_chemin);

    int chemin_a_etoile[NMAX];
    int index_chemin_star = a_star(aretes, nb_ar, noeud_joueur, numero_case_sortie, manhattan, chemin_a_etoile);

    int prec[NMAX], dist[NMAX], chemin_djikstra[NMAX];
    dijkstra(aretes, nb_ar, noeud_joueur, NMAX, prec, dist);
    int index_fin_djikstra = reconstruire_chemin(prec, noeud_joueur, numero_case_sortie, chemin_djikstra, NMAX);

    while (!quit)
    {
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT || (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE))
                quit = 1;
            if (e.type == SDL_KEYDOWN)
            {
                if (e.key.keysym.sym == SDLK_d)
                    affichage_distances = !affichage_distances;
                if (e.key.keysym.sym == SDLK_c)
                {
                    affichage_chemin = !affichage_chemin;
                    mode = 1;
                }
                if (e.key.keysym.sym == SDLK_a)
                {
                    affichage_chemin = !affichage_chemin;
                    mode = 2;
                }
                if (e.key.keysym.sym == SDLK_j)
                {
                    affichage_chemin = !affichage_chemin;
                    mode = 3;
                }
            }
        }

        // ---- Mouvement clavier ----
        if (!en_mouvement)
        {
            const Uint8 *keystates = SDL_GetKeyboardState(NULL);
            int dir_x = 0, dir_y = 0;
            if (keystates[SDL_SCANCODE_UP]) dir_y = -1;
            else if (keystates[SDL_SCANCODE_DOWN]) dir_y = 1;
            else if (keystates[SDL_SCANCODE_LEFT]) dir_x = -1;
            else if (keystates[SDL_SCANCODE_RIGHT]) dir_x = 1;

            if (dir_x != 0 || dir_y != 0)
            {
                int x = noeud_joueur % WIDTH;
                int y = noeud_joueur / WIDTH;
                int new_x = x + dir_x;
                int new_y = y + dir_y;

                if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT)
                {
                    int new_node = new_y * WIDTH + new_x;
                    for (int i = 0; i < nb_ar; i++)
                    {
                        int n1 = aretes[i].y1 * WIDTH + aretes[i].x1;
                        int n2 = aretes[i].y2 * WIDTH + aretes[i].x2;
                        if ((n1 == noeud_joueur && n2 == new_node) || (n2 == noeud_joueur && n1 == new_node))
                        {
                            noeud_joueur = new_node;
                            cible_x = new_x * TILE_SIZE;
                            cible_y = new_y * TILE_SIZE;
                            en_mouvement = 1;
                            break;
                        }
                    }
                }
            }
        }

        Uint32 now = SDL_GetTicks();
        float delta_time = (now - last_frame_time) / 1000.0f;
        last_frame_time = now;

        if (en_mouvement)
        {
            float dx = cible_x - joueur_x;
            float dy = cible_y - joueur_y;
            float dist = sqrtf(dx * dx + dy * dy);

            if (dist < VITESSE * delta_time)
            {
                joueur_x = cible_x;
                joueur_y = cible_y;
                en_mouvement = 0;
            }
            else
            {
                joueur_x += VITESSE * delta_time * dx / dist;
                joueur_y += VITESSE * delta_time * dy / dist;
            }
        }

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderClear(renderer);
        afficher_labyrinthe(renderer, tileset, matrice);

        if (affichage_distances)
            afficher_distances(renderer, font, distances, distance_max);

        if (affichage_chemin)
        {
            if (mode == 1)
                afficher_chemin(renderer, chemin, taille_chemin);
            else if (mode == 2)
                afficher_chemin(renderer, chemin_a_etoile, index_chemin_star);
            else if (mode == 3)
                afficher_chemin(renderer, chemin_djikstra, index_fin_djikstra);
        }

        if (SDL_GetTicks() > last_frame_time + ANIMATION_SPEED)
        {
            current_frame = (current_frame + 1) % FRAME_COUNT;
        }

        afficher_joueur(renderer, joueur_texture, joueur_x, joueur_y, current_frame);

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

