#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define DIRS 4

typedef struct
{
    int x1, y1, x2, y2;
} arete;

int rows, cols;
int total_cells;
int *parent;

// représente les murs : walls[y][x][d], d = 0:haut, 1:droite, 2:bas, 3:gauche
bool walls[MAX_ROWS][MAX_COLS][DIRS];

int dirX[DIRS] = {0, 1, 0, -1};
int dirY[DIRS] = {-1, 0, 1, 0};

void initialiser_ensembles()
{
    parent = malloc(rows * cols * sizeof(int));
    for (int i = 0; i < rows * cols; i++)
    {
        parent[i] = i; // chaque case est son propre parent au départ
    }
}

int trouver_racine(int x) // fonction précédement utilisée
{
    if (parent[x] != x)
        parent[x] = trouver_racine(parent[x]);
    return parent[x];
}

// fusionne les ensembles contenant a et b.
void fusionner_ensembles(int a, int b)
{
    parent[trouver_racine(a)] = trouver_racine(b); // on connecte deux cellules
}

int identifiant_case(int x, int y)
{
    return y * cols + x; // id unique
} // permet de représenter la grille 2D comme une grille 1D

void remove_wall(int x1, int y1, int x2, int y2)
{
    int dx = x2 - x1;
    int dy = y2 - y1;
    if (dx == 1)
    {
        walls[y1][x1][1] = false;
        walls[y2][x2][3] = false;
    }
    else if (dx == -1)
    {
        walls[y1][x1][3] = false;
        walls[y2][x2][1] = false;
    }
    else if (dy == 1)
    {
        walls[y1][x1][2] = false;
        walls[y2][x2][0] = false;
    }
    else if (dy == -1)
    {
        walls[y1][x1][0] = false;
        walls[y2][x2][2] = false;
    }
} // enleve le mur entre deux cases voisines
// false pour ouverture d'un passage

// Mélange Fisher-Yates
void fisher_yate(arete *tab_arretes, int count)
{
    for (int i = count - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);
        arete tmp = tab_arretes[i];
        tab_arretes[i] = tab_arretes[j];
        tab_arretes[j] = tmp; // on swap
    }
}

