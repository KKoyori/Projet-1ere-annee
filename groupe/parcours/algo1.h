#ifndef ALGO1_H
#define ALGO1_H

#include "fisher-yate.h"
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
  int x, y;
} Point;

bool isValid(int x, int y);
int getLabyValue(int laby[MAX_SIZE][MAX_SIZE], int x, int y);
void initDist(Point destination, int distance[MAX_SIZE][MAX_SIZE],
              bool visited[MAX_SIZE][MAX_SIZE]);
void calculDistInit(const int dx[4], const int dy[4],
                    const int directionValues[4],
                    int distance[MAX_SIZE][MAX_SIZE],
                    int laby[MAX_SIZE][MAX_SIZE], Point destination);
Point trouverProchainNoeud(Point noeudCourant, int laby[MAX_SIZE][MAX_SIZE],
                           const int dx[4], const int dy[4],
                           const int directionValues[4],
                           int distance[MAX_SIZE][MAX_SIZE],
                           bool visited[MAX_SIZE][MAX_SIZE]);
void algo1(int laby[MAX_SIZE][MAX_SIZE], int distance[MAX_SIZE][MAX_SIZE],
           bool visited[MAX_SIZE][MAX_SIZE], Point start, Point destination,
           const int dx[4], const int dy[4], const int directionValues[4],
           int chemin_noeud[HEIGHT * WIDTH * 2], int *taille_chemin_noeud,
           int matrice[MAX_SIZE][MAX_SIZE]);
#endif