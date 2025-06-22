#ifndef A_STAR
#define A_STAR

#include "bfs.h"
#include "fisher-yate.h"
#include "graphe_couple.h"
#include "queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "tas.h"

#define WIDTH 10  // Largeur du labyrinthe
#define HEIGHT 10 // Hauteur du labyrinthe
#define NMAX (WIDTH*HEIGHT)

#define TAILLE_MAX 10
#define NB_MAX_ARETES (TAILLE_MAX * (TAILLE_MAX - 1) / 2)
int manhattan(int x1, int y1, int x2, int y2);
int euclidienne(int x1, int y1, int x2, int y2);
int tchebychev(int x1, int y1, int x2, int y2);
int a_star(
    arete *arretes, int nb_ar,
    int dep, int arv,
    int (*heuristique)(int, int, int, int),
    int *chemin
);
int coord_to_index_star(int x, int y);
                 

#endif