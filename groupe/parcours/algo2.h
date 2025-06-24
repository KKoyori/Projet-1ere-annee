#ifndef ALGO2_H
#define ALGO2_H

#include "fisher-yate.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure pour un point dans le labyrinthe
typedef struct Point {
  int x, y;
} Point;

// Structure pour un nœud dans la pile
typedef struct pileNoeud {
  Point point;
  struct pileNoeud *next;
} pileNoeud;

pileNoeud *creerPileNoeud(int x, int y);
void empiler(pileNoeud **top, int x, int y);
Point depiler(pileNoeud **top);
bool isVisited(bool **visited, int x, int y);
void markVisited(bool **visited, int x, int y);
void algo2(int *maze, int width, int height, int startX, int startY, int destX,
           int destY, int chemin_noeud[HEIGHT * WIDTH * 2],
           int *taille_chemin_noeud);

#endif