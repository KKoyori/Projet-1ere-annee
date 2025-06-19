#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#define WIDTH 10  // Largeur du labyrinthe
#define HEIGHT 10 // Hauteur du labyrinthe
#define TILE_SIZE 32

#define haut 1
#define droite 2
#define bas 4
#define gauche 8

typedef struct
{
    int x1, y1, x2, y2; // Coordonnées des cases connectées par l'arête
    int weight;         // Poids de l'arête
} arete;

typedef struct
{
    int parent;
    int hauteur;
} part;

void initialiser_partition(part partitions[], int size)
{
    for (int i = 0; i < size; i++)
    {
        partitions[i].parent = i;
        partitions[i].hauteur = 1;
    }
}

int trouver_racine(part partitions[], int i)
{
    if (partitions[i].parent != i)
    {
        return trouver_racine(partitions, partitions[i].parent);
    }
    return partitions[i].parent;
}

void fusion(part partitions[], int x, int y)
{
    int rX = trouver_racine(partitions, x);
    int rY = trouver_racine(partitions, y);

    if (rX == rY)
        return;

    if (partitions[rX].hauteur < partitions[rY].hauteur)
    {
        partitions[rX].parent = rY;
    }
    else if (partitions[rX].hauteur > partitions[rY].hauteur)
    {
        partitions[rY].parent = rX;
    }
    else
    {
        partitions[rY].parent = rX;
        partitions[rX].hauteur++;
    }
}

// Mélange aléatoire des arêtes avec fisher-yate
void fisheryate(arete aretes[], int n)
{
    for (int i = n - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);
        arete temp = aretes[i];
        aretes[i] = aretes[j];
        aretes[j] = temp;
    }
}

int comp_ar(arete a)
{
    int x1 = a.x1;
    int y1 = a.y1;
    int x2 = a.x2;
    int y2 = a.y2;
    if (x1 == x2)
    {
        if (y1 > y2)
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }
    else
    {
        if (x1 > x2)
        {
            return 3;
        }
        else
        {
            return 2;
        }
    }
}

void crea_laby(char laby[2 * HEIGHT + 1][2 * WIDTH + 1],
               arete aretes[HEIGHT * WIDTH * 2], int *nb_ar,
               int matrice[WIDTH][HEIGHT])
{

    int nb_arete = 0;

    // Initialisation des arêtes entre cases adjacentes
    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            if (x < WIDTH - 1)
            { // Arête horizontale
                aretes[nb_arete++] = (arete){x, y, x + 1, y, rand()};
            }
            if (y < HEIGHT - 1)
            { // Arête verticale
                aretes[nb_arete++] = (arete){x, y, x, y + 1, rand()};
            }
        }
    }

    // Mélanger aléatoirement les arêtes au lieu de trier
    fisheryate(aretes, nb_arete);

    part partitions[WIDTH * HEIGHT];
    initialiser_partition(partitions, WIDTH * HEIGHT);

    // Initialiser le labyrinthe avec des murs partout
    for (int y = 0; y < 2 * HEIGHT + 1; y++)
    {
        for (int x = 0; x < 2 * WIDTH + 1; x++)
        {
            laby[y][x] = (y % 2 == 0 || x % 2 == 0) ? '#' : ' ';
        }
    }

    // printlaby(laby);
    // afficher_matrice(matrice);

    int i = 0;

    // Construire l'arbre couvrant (labyrinthe sans cycles) : Kruskal
    while (i != nb_arete + 1)
    {
        arete e = aretes[i];
        int case1 = e.x1 * WIDTH + e.y1;
        int case2 = e.x2 * WIDTH + e.y2;
        // afficher_arete(e);

        if (trouver_racine(partitions, case1) !=
            trouver_racine(partitions, case2))
        { // si pas de la même classe
            fusion(partitions, case1, case2);
            i++;

            int test = comp_ar(e);
            switch (test)
            {
            case 0:
                matrice[e.x1][e.y1] = matrice[e.x1][e.y1] - 2;
                matrice[e.x2][e.y2] = matrice[e.x2][e.y2] - 8;
                break;
            case 1:
                matrice[e.x1][e.y1] = matrice[e.x1][e.y1] - 8;
                matrice[e.x2][e.y2] = matrice[e.x2][e.y2] - 2;
                break;
            case 2:
                matrice[e.x1][e.y1] = matrice[e.x1][e.y1] - 4;
                matrice[e.x2][e.y2] = matrice[e.x2][e.y2] - 1;
                break;
            case 3:
                matrice[e.x1][e.y1] = matrice[e.x1][e.y1] - 1;
                matrice[e.x2][e.y2] = matrice[e.x2][e.y2] - 4;
                break;
            }

            // Supprimer le mur entre les deux cellules
            if (e.y1 != e.y2)
            { // Mur horizontal à enlever
                laby[2 * e.x1 + 1][2 * e.y1 + 2] = ' ';
            }
            else
            { // Mur vertical à enlever
                laby[2 * e.x1 + 2][2 * e.y1 + 1] = ' ';
            }
        }
        else
        {
            aretes[i] = aretes[nb_arete];
            nb_arete--;
        }
        // printlaby(laby);
        // afficher_matrice(matrice);
    }

    *nb_ar = nb_arete;

    int x_sortie;
    int y_sortie;
    int rdm;
    int pos_arete = rand() % 4; // 0: haut, 1: bas, 2: gauche, 3: droite
    switch (pos_arete)
    {
    case 0: // Sortie en haut
        rdm = 2 * (rand() % WIDTH) + 1;
        laby[0][rdm] = ' ';
        x_sortie = 0;
        y_sortie = rdm;
        break;
    case 1: // Sortie en bas
        rdm = 2 * (rand() % WIDTH) + 1;
        laby[2 * HEIGHT][rdm] = ' ';
        x_sortie = 2 * HEIGHT;
        y_sortie = rdm;
        break;
    case 2: // Sortie à gauche
        rdm = 2 * (rand() % HEIGHT) + 1;
        laby[rdm][0] = ' ';
        x_sortie = rdm;
        y_sortie = 0;
        break;
    case 3: // Sortie à droite
        rdm = 2 * (rand() % HEIGHT) + 1;
        laby[rdm][2 * WIDTH] = ' ';
        x_sortie = rdm;
        y_sortie = 2 * WIDTH;
        break;
    }
    printf("Coordonnées sortie laby : (%d %d)\n", x_sortie, y_sortie);
    if (x_sortie == 0)
    {
        y_sortie = (y_sortie / 2);
        matrice[x_sortie][y_sortie] = matrice[x_sortie][y_sortie] - 1;
    }
    else if (x_sortie == 2 * HEIGHT)
    {
        x_sortie = HEIGHT - 1;
        y_sortie = (y_sortie / 2);
        matrice[x_sortie][y_sortie] = matrice[x_sortie][y_sortie] - 4;
    }
    else if (y_sortie == 0)
    {
        x_sortie = (x_sortie / 2);
        matrice[x_sortie][y_sortie] = matrice[x_sortie][y_sortie] - 8;
    }
    else
    {
        y_sortie = WIDTH - 1;
        x_sortie = (x_sortie / 2);
        matrice[x_sortie][y_sortie] = matrice[x_sortie][y_sortie] - 2;
    }
    printf("Coordonnées sortie matrice : (%d %d)\n", x_sortie, y_sortie);
}

void printlaby(char laby[2 * HEIGHT + 1][2 * WIDTH + 1])
{
    for (int x = 0; x < 2 * HEIGHT + 1; x++)
    {
        for (int y = 0; y < 2 * WIDTH + 1; y++)
        {
            if (laby[x][y] == '#')
            {
                printf("█"); // Mur
                             // printf("x");
            }
            else
            {
                printf(" "); // Passage
            }
        }
        printf("\n");
    }
}

void remplir_matrice(int tab[WIDTH][HEIGHT])
{
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            tab[i][j] = 15;
        }
    }
}

void afficher_matrice(int tab[WIDTH][HEIGHT])
{
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            printf("%d ", tab[i][j]);
        }
        printf("\n");
    }
}

void afficher_arete(arete a)
{
    printf("(%d %d) - (%d %d)\n", a.x1, a.y1, a.x2, a.y2);
}

int main()
{
    srand(time(NULL));

    arete aretes[HEIGHT * WIDTH * 2];
    int nb_ar = 0;
    int matrice[WIDTH][HEIGHT];
    char laby[2 * HEIGHT + 1][2 * WIDTH + 1];

    remplir_matrice(matrice);
    crea_laby(laby, aretes, &nb_ar, matrice);

    printf("%d\n", nb_ar);
    afficher_matrice(matrice);
    printf("Labyrinthe :\n");
    printlaby(laby);

    // Initialisation de SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        fprintf(stderr, "Erreur SDL_Init: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Labyrinthe SDL",
                                          SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED,
                                          TILE_SIZE * (2 * WIDTH + 1),
                                          TILE_SIZE * (2 * HEIGHT + 1),
                                          SDL_WINDOW_SHOWN);
    if (!window)
    {
        fprintf(stderr, "Erreur création fenêtre: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer)
    {
        fprintf(stderr, "Erreur création renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Couleur de fond : blanc
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    // Couleur des murs : noir
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

    for (int y = 0; y < 2 * HEIGHT + 1; y++)
    {
        for (int x = 0; x < 2 * WIDTH + 1; x++)
        {
            if (laby[y][x] == '#')
            {
                SDL_Rect mur = {x * TILE_SIZE, y * TILE_SIZE, TILE_SIZE, TILE_SIZE};
                SDL_RenderFillRect(renderer, &mur);
            }
        }
    }

    SDL_RenderPresent(renderer);

    // Pause
    SDL_Event e;
    int quit = 0;
    while (!quit)
    {
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT || (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE))
            {
                quit = 1;
            }
        }
        SDL_Delay(10);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

