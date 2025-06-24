#include "fisher-yate.h"
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Directions: haut, droite, bas, gauche
const int dx[] = {1, 0, -1, 0};
const int dy[] = {0, 1, 0, -1};
const int directionValues[] = {
    4, 2, 1, 8}; // Ajusté pour correspondre aux nouvelles directions

typedef struct {
  int x, y;
} Point;

int laby[MAX_SIZE][MAX_SIZE];
int distance[MAX_SIZE][MAX_SIZE];
bool visited[MAX_SIZE][MAX_SIZE];

bool isValid(int x, int y) {
  return x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH;
}

int getLabyValue(int x, int y) { return laby[x][y]; }

void initDist(Point destination) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      distance[i][j] = INT_MAX;
      visited[i][j] = false;
    }
  }
  distance[destination.x][destination.y] = 0;
}

void calculDistInit() {
  bool updated;
  do {
    updated = false;
    for (int x = 0; x < HEIGHT; x++) {
      for (int y = 0; y < WIDTH; y++) {
        if (distance[x][y] != INT_MAX) {
          for (int d = 0; d < 4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];
            if (isValid(nx, ny) && !(getLabyValue(x, y) & directionValues[d])) {
              int nvlDistance = distance[x][y] + 1;
              if (nvlDistance < distance[nx][ny]) {
                distance[nx][ny] = nvlDistance;
                updated = true;
              }
            }
          }
        }
      }
    }
  } while (updated);
}

Point trouverProchainNOeud(Point noeudCourant) {
  Point prochainNoeud = {-1, -1};
  int minDistance = INT_MAX;
  for (int d = 0; d < 4; d++) {
    int nx = noeudCourant.x + dx[d];
    int ny = noeudCourant.y + dy[d];
    if (isValid(nx, ny) &&
        !(getLabyValue(noeudCourant.x, noeudCourant.y) & directionValues[d])) {
      if (distance[nx][ny] < minDistance) {
        minDistance = distance[nx][ny];
        prochainNoeud.x = nx;
        prochainNoeud.y = ny;
      }
    }
  }
  return prochainNoeud;
}

void algo1(Point start, Point destination) {
  initDist(destination);
  calculDistInit();

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%2d ", distance[i][j]);
    }
    printf("\n");
  }

  Point noeudCourant = start;
  printf("Commencement aux coordonnées: (%d, %d)\n", noeudCourant.x,
         noeudCourant.y);

  while (noeudCourant.x != destination.x || noeudCourant.y != destination.y) {
    Point prochainNoeud = trouverProchainNOeud(noeudCourant);
    if (prochainNoeud.x == -1 && prochainNoeud.y == -1) {
      printf("Pas de chemin trouvé jusqu'à la destination.\n");
      return;
    }
    noeudCourant = prochainNoeud;
    printf("Déplacement aux coordonnées: (%d, %d)\n", noeudCourant.x,
           noeudCourant.y);
  }
  printf("Destination atteinte aux coordonnées: (%d, %d)\n", noeudCourant.x,
         noeudCourant.y);
}

int main() {

  srand(time(NULL));

  // printf("%d\n", WIDTH);
  // printf("%d\n", HEIGHT);

  int mat[HEIGHT][WIDTH];
  remplir_matrice(mat);
  char laby[2 * HEIGHT + 1][2 * WIDTH + 1];
  int sortie;
  arete aretes[HEIGHT * WIDTH * 2];
  int nb_aretes;
  int destX, destY;
  int startX = 0, startY = 0; // Coordonnées de départ

  crea_laby(laby, aretes, &nb_aretes, mat, &sortie, 0, 0);
  printlaby(laby);

  destX = sortie / WIDTH;
  destY = sortie % WIDTH; // Coordonnées de destination

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      laby[i][j] = mat[i][j];
    }
  }

  Point start = {startX, startY};
  Point destination = {destX, destY};

  algo1(start, destination);

  return 0;
}
