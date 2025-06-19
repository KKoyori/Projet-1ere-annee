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

int trouver_racine(int x) //fonction précédement utilisée
{
    if (parent[x] != x)
        parent[x] = trouver_racine(parent[x]);
    return parent[x];
}


