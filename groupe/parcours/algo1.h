#ifndef ALGO1_H
#define ALGO1_H

#include "fisher-yate.h"
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE HEIGHT *WIDTH

typedef struct {
  int x, y;
} Point;

bool isValid(int x, int y);
int getLabyValue(int *laby, int x, int y);
void initDist(Point destination, int *distance);
void initializeVisited(bool *visited);
void calculDist(const int dx[4], const int dy[4], const int directionValues[4],
                int *distance, int *laby);
void updateMatrice(int *matrice_decouverte, Point noeudCourant);
Point trouverProchainNoeud(int *laby, int *distance, Point noeudCourant,
                           const int dx[4], const int dy[4],
                           const int directionValues[4]);
void algo1(int *laby, int *matrice_decouverte, Point start, Point destination,
           const int dx[4], const int dy[4], const int directionValues[4],
           int chemin_noeud[HEIGHT * WIDTH * 2], int *taille_chemin_noeud);
#endif