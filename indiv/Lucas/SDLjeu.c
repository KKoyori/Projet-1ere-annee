#include <SDL2/SDL.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define TAILLE_CASE 32
#define LARGEUR_GRILLE 20
#define HAUTEUR_GRILLE 15

#define NBR_ENNEMI 2

typedef struct ennemi
{ // modélisation d'un ennemi
    int x, y;
    int dir_x;
    int dir_y;
} ennemi;

ennemi enemies[NBR_ENNEMI];

// Grille simple : 1 = mur, 2 = point, 0 = vide
int grille[HAUTEUR_GRILLE][LARGEUR_GRILLE] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 1},
    {1, 2, 1, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 1, 2, 1, 1, 2, 1},
    {1, 2, 1, 0, 1, 2, 1, 0, 2, 2, 2, 2, 1, 0, 1, 2, 1, 0, 2, 1},
    {1, 2, 1, 0, 1, 2, 1, 0, 1, 1, 1, 1, 1, 0, 1, 2, 1, 0, 2, 1},
    {1, 2, 2, 0, 0, 2, 2, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 0, 2, 1},
    {1, 2, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 2, 1},
    {1, 2, 1, 0, 1, 0, 0, 0, 1, 0, 1, 0, 0, 0, 1, 0, 1, 0, 2, 1},
    {1, 2, 2, 0, 1, 0, 1, 0, 2, 2, 2, 0, 1, 0, 1, 0, 2, 2, 2, 1},
    {1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1},
    {1, 2, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 2, 2, 2, 1},
    {1, 2, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1},
    {1, 2, 2, 2, 2, 2, 2, 2, 2, 0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
};

int pacman_x = 1; // Position initiale (en cases)
int pacman_y = 1;
int score = 0;

ennemi creer_ennemi()
{
    ennemi e;
    int x, y;

    do
    {
        x = rand() % LARGEUR_GRILLE;
        y = rand() % HAUTEUR_GRILLE;
    } while (grille[y][x] == 1);

    e.dir_x = 0;
    e.dir_y = 0;

    return e;
}
