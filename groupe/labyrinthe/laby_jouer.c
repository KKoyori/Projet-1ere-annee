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

#define NORD 1
#define EST 2
#define SUD 4
#define OUEST 8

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
    SDL_Rect dest = {(int)joueur_x, (int)joueur_y, TILE_SIZE, TILE_SIZE};
    SDL_RenderCopy(renderer, joueur_texture, &src, &dest);
}

// Constants pour les murs (adaptés à ta matrice)
#define MUR_HAUT 1
#define MUR_DROITE 2
#define MUR_BAS 4
#define MUR_GAUCHE 8

#define MUR_EPAISSEUR 6

int collision_mur(int matrice[WIDTH][HEIGHT], float x, float y, float dx, float dy)
{
    // Position future
    float futur_x = x + dx;
    float futur_y = y + dy;

    // Coordonnées case actuelle et future
    int case_x = (int)(x / TILE_SIZE);
    int case_y = (int)(y / TILE_SIZE);
    int case_futur_x = (int)(futur_x / TILE_SIZE);
    int case_futur_y = (int)(futur_y / TILE_SIZE);

    // Position relative dans la case (pixels, 0..TILE_SIZE)
    float pos_rel_x = fmod(futur_x, TILE_SIZE);
    float pos_rel_y = fmod(futur_y, TILE_SIZE);

    // On vérifie d'abord les murs dans la case actuelle
    int mur = matrice[case_x][case_y];

    // Test déplacement horizontal
    if (dx > 0)
    { // déplacement vers la droite
        // Vérifie mur à droite (bit 2 == 2)
        if ((mur & 2) == 2)
        {
            if (pos_rel_x + MUR_EPAISSEUR >= TILE_SIZE)
            {
                // Collision avec mur droit
                return 0; // collision détectée
            }
        }
    }
    else if (dx < 0)
    { // déplacement vers la gauche
        // Mur à gauche (bit 8)
        if ((mur & 8) == 8)
        {
            if (pos_rel_x <= MUR_EPAISSEUR)
            {
                return 0;
            }
        }
    }

    // Test déplacement vertical
    if (dy > 0)
    { // déplacement vers le bas
        // Mur en bas (bit 4)
        if ((mur & 4) == 4)
        {
            if (pos_rel_y + MUR_EPAISSEUR >= TILE_SIZE)
            {
                return 0;
            }
        }
    }
    else if (dy < 0)
    { // déplacement vers le haut
        // Mur en haut (bit 1)
        if ((mur & 1) == 1)
        {
            if (pos_rel_y <= MUR_EPAISSEUR)
            {
                return 0;
            }
        }
    }

    // Vérification supplémentaire pour les murs de la case voisine (si on est proche d'une limite)
    // Exemple : si on avance vers la droite, on doit aussi vérifier la case à droite
    if (dx > 0 && case_futur_x != case_x)
    {
        int mur_droite = matrice[case_futur_x][case_y];
        if ((mur_droite & 8) == 8)
        { // Mur à gauche de la case de droite
            if (pos_rel_x + MUR_EPAISSEUR >= TILE_SIZE)
            {
                return 0;
            }
        }
    }
    if (dx < 0 && case_futur_x != case_x)
    {
        int mur_gauche = matrice[case_futur_x][case_y];
        if ((mur_gauche & 2) == 2)
        { // Mur à droite de la case de gauche
            if (pos_rel_x <= MUR_EPAISSEUR)
            {
                return 0;
            }
        }
    }

    if (dy > 0 && case_futur_y != case_y)
    {
        int mur_bas = matrice[case_x][case_futur_y];
        if ((mur_bas & 1) == 1)
        { // Mur en haut de la case du bas
            if (pos_rel_y + MUR_EPAISSEUR >= TILE_SIZE)
            {
                return 0;
            }
        }
    }
    if (dy < 0 && case_futur_y != case_y)
    {
        int mur_haut = matrice[case_x][case_futur_y];
        if ((mur_haut & 4) == 4)
        { // Mur en bas de la case du haut
            if (pos_rel_y <= MUR_EPAISSEUR)
            {
                return 0;
            }
        }
    }

    // Si aucune collision détectée
    return 1;
}

int main()
{
    float joueur_x = (WIDTH / 2 - 1) * TILE_SIZE;
    float joueur_y = (HEIGHT / 2) * TILE_SIZE;
    float vitesse = 150.0f;

    int dir_x = 0;
    int dir_y = 0;
    srand(time(NULL));

    arete aretes[HEIGHT * WIDTH * 2];
    int nb_ar = 0;
    int matrice[WIDTH][HEIGHT];
    char laby[2 * HEIGHT + 1][2 * WIDTH + 1];
    int numero_case_sortie;
    int affichage_distances = 0;
    int affichage_chemin = 0;
    int mode = 1; // chemin par défaut : BFS

    int current_frame = 0;
    Uint32 last_frame_time = 0;
    Uint32 last_move_time = SDL_GetTicks();
    const Uint32 MOVE_DELAY = 250;
    int indice_pas = 0;

    int noeud_joueur = (HEIGHT / 2) * WIDTH + (WIDTH / 2) - 1;

    remplir_matrice(matrice);
    crea_laby(laby, aretes, &nb_ar, matrice, &numero_case_sortie, 1, 0.4);

    printf("%d arêtes générées\n", nb_ar);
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

    SDL_Window *window = SDL_CreateWindow("Labyrinthe", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          WIDTH * TILE_SIZE, HEIGHT * TILE_SIZE, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    SDL_Texture *tileset = charger_textures(renderer, "Tileset.png");
    SDL_Texture *joueur_texture = IMG_LoadTexture(renderer, "sprite_perso/sprites/knight.png");
    if (!joueur_texture)
    {
        printf("Erreur chargement sprite joueur : %s\n", IMG_GetError());
        exit(1);
    }

    // --- Distances depuis la sortie ---
    int *distances = bfs_from_laby(aretes, nb_ar, numero_case_sortie);
    int distance_max = 0;
    for (int i = 0; i < WIDTH * HEIGHT; i++)
        if (distances[i] > distance_max)
            distance_max = distances[i];

    // --- Chemins ---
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

    SDL_Event e;
    int quit = 0;
    static Uint32 previous_time = 0;

    while (!quit)
    {
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT || (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE))
                quit = 1;

            if (e.type == SDL_KEYDOWN)
            {
                switch (e.key.keysym.sym)
                {
                case SDLK_z:
                    dir_y = -1;
                    break;
                case SDLK_s:
                    dir_y = 1;
                    break;
                case SDLK_q:
                    dir_x = -1;
                    break;
                case SDLK_d:
                    dir_x = 1;
                    break;

                case SDLK_c:
                    affichage_chemin = !affichage_chemin;
                    mode = 1;
                    break;

                case SDLK_a:
                    affichage_chemin = !affichage_chemin;
                    mode = 2;
                    break;

                case SDLK_j:
                    affichage_chemin = !affichage_chemin;
                    mode = 3;
                    break;

                case SDLK_v:
                    affichage_distances = !affichage_distances;
                    break;
                }
            }

            if (e.type == SDL_KEYUP)
            {
                switch (e.key.keysym.sym)
                {
                case SDLK_z:
                    if (dir_y == -1)
                        dir_y = 0;
                    break;
                case SDLK_s:
                    if (dir_y == 1)
                        dir_y = 0;
                    break;
                case SDLK_q:
                    if (dir_x == -1)
                        dir_x = 0;
                    break;
                case SDLK_d:
                    if (dir_x == 1)
                        dir_x = 0;
                    break;
                }
            }
        }

        Uint32 current_time = SDL_GetTicks();
        float delta_time = (current_time - previous_time) / 1000.0f;
        previous_time = current_time;

        // Animation joueur
        if (current_time > last_frame_time + ANIMATION_SPEED)
        {
            current_frame = (current_frame + 1) % FRAME_COUNT;
            last_frame_time = current_time;
        }

        // Déplacement
        float dx = dir_x * vitesse * delta_time;
        float dy = dir_y * vitesse * delta_time;

        float new_x = joueur_x;
        float new_y = joueur_y;

        // Position actuelle en cases
        int case_x = (int)(joueur_x / TILE_SIZE);
        int case_y = (int)(joueur_y / TILE_SIZE);

        case_x = (case_x < 0) ? 0 : (case_x >= WIDTH) ? WIDTH - 1
                                                      : case_x;
        case_y = (case_y < 0) ? 0 : (case_y >= HEIGHT) ? HEIGHT - 1
                                                       : case_y;

        // Test déplacement sur X seul
        float futur_x = joueur_x + dx;
        if (collision_mur(matrice, joueur_x, joueur_y, dx, 0))
            new_x = joueur_x + dx;

        // Mise à jour case_x
        case_x = (int)(new_x / TILE_SIZE);
        case_x = (case_x < 0) ? 0 : (case_x >= WIDTH) ? WIDTH - 1
                                                      : case_x;

        // Test déplacement sur Y seul
        if (collision_mur(matrice, new_x, joueur_y, 0, dy))
            new_y = joueur_y + dy;

        joueur_x = new_x;
        joueur_y = new_y;

        joueur_x = new_x;
        joueur_y = new_y;
        // Affichage
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderClear(renderer);

        afficher_labyrinthe(renderer, tileset, matrice);

        if (affichage_distances)
            afficher_distances(renderer, font, distances, distance_max);

        if (affichage_chemin)
        {
            switch (mode)
            {
            case 1:
                afficher_chemin(renderer, chemin, taille_chemin);
                break;
            case 2:
                afficher_chemin(renderer, chemin_a_etoile, index_chemin_star);
                break;
            case 3:
                afficher_chemin(renderer, chemin_djikstra, index_fin_djikstra);
                break;
            }
        }

        afficher_joueur(renderer, joueur_texture, joueur_x, joueur_y, current_frame);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(joueur_texture);
    SDL_DestroyTexture(tileset);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_CloseFont(font);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();

    return 0;
}
