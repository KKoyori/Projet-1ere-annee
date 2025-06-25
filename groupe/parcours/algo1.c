#include "algo1.h"
#include "fisher-yate.h"
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

bool isValid(int x, int y) {
  return x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH;
}

int getLabyValue(int laby[MAX_SIZE][MAX_SIZE], int x, int y) {
  return laby[x][y];
}

void initDist(Point destination, int distance[MAX_SIZE][MAX_SIZE],
              bool visited[MAX_SIZE][MAX_SIZE]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      distance[i][j] = INT_MAX;
      visited[i][j] = false;
    }
  }
  distance[destination.x][destination.y] = 0;
}

void calculDistInit(const int dx[4], const int dy[4],
                    const int directionValues[4],
                    int distance[MAX_SIZE][MAX_SIZE],
                    int laby[MAX_SIZE][MAX_SIZE]) {
  bool updated;
  do {
    updated = false;
    for (int x = 0; x < HEIGHT; x++) {
      for (int y = 0; y < WIDTH; y++) {
        if (distance[x][y] != INT_MAX) {
          for (int d = 0; d < 4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];
            if (isValid(nx, ny) &&
                !(getLabyValue(laby, x, y) & directionValues[d])) {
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

Point trouverProchainNoeud(Point noeudCourant, int laby[MAX_SIZE][MAX_SIZE],
                           const int dx[4], const int dy[4],
                           const int directionValues[4],
                           int distance[MAX_SIZE][MAX_SIZE]) {
  Point prochainNoeud = {-1, -1};
  int minDistance = INT_MAX;
  for (int d = 0; d < 4; d++) {
    int nx = noeudCourant.x + dx[d];
    int ny = noeudCourant.y + dy[d];
    if (isValid(nx, ny) &&
        !(getLabyValue(laby, noeudCourant.x, noeudCourant.y) &
          directionValues[d])) {
      if (distance[nx][ny] < minDistance) {
        minDistance = distance[nx][ny];
        prochainNoeud.x = nx;
        prochainNoeud.y = ny;
      }
    }
  }
  return prochainNoeud;
}

void algo1(int *laby, int *matrice_decouverte, int distance[MAX_SIZE][MAX_SIZE],
           bool visited[MAX_SIZE][MAX_SIZE], Point start, Point destination,
           const int dx[4], const int dy[4], const int directionValues[4],
           int chemin_noeud[HEIGHT * WIDTH * 2], int *taille_chemin_noeud) {
  initDist(destination, distance, visited);
  calculDistInit(dx, dy, directionValues, distance, laby);

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%2d ", distance[i][j]);
    }
    printf("\n");
  }

  Point noeudCourant = start;
  printf("Commencement aux coordonnées: (%d, %d)\n", noeudCourant.x,
         noeudCourant.y);
  int taille = 1;
  chemin_noeud[taille - 1] = noeudCourant.x * WIDTH + noeudCourant.y;

  while (noeudCourant.x != destination.x || noeudCourant.y != destination.y) {
    Point prochainNoeud = trouverProchainNoeud(noeudCourant, laby, dx, dy,
                                               directionValues, distance);
    if (prochainNoeud.x == -1 && prochainNoeud.y == -1) {
      printf("Pas de chemin trouvé jusqu'à la destination.\n");
      return;
    }
    noeudCourant = prochainNoeud;
    printf("Déplacement aux coordonnées: (%d, %d)\n", noeudCourant.x,
           noeudCourant.y);
    chemin_noeud[taille++] = noeudCourant.x * WIDTH + noeudCourant.y;
  }
  printf("Destination atteinte aux coordonnées: (%d, %d)\n", noeudCourant.x,
         noeudCourant.y);
  *taille_chemin_noeud = taille;
}

int main() {

  srand(time(NULL));

  // Directions: haut, droite, bas, gauche
  const int dx[] = {1, 0, -1, 0};
  const int dy[] = {0, 1, 0, -1};
  const int directionValues[] = {
      4, 2, 1, 8}; // Ajusté pour correspondre aux nouvelles directions
  int laby[HEIGHT * WIDTH];
  int distance[MAX_SIZE][MAX_SIZE];
  bool visited[MAX_SIZE][MAX_SIZE];

  // printf("%d\n", WIDTH);
  // printf("%d\n", HEIGHT);

  int mat[HEIGHT][WIDTH];
  remplir_matrice(mat);
  char txt[2 * HEIGHT + 1][2 * WIDTH + 1];
  int sortie;

  arete aretes[HEIGHT * WIDTH * 2];
  int nb_aretes;
  int x_sortie_laby; // inutile mais pour mode textuel
  int y_sortie_laby; // inutile mais besoin pour mode textuel

  int destX, destY;
  int startX = 0, startY = 0; // Coordonnées de départ

  crea_laby(txt, aretes, &nb_aretes, mat, &sortie, 0, 0, &x_sortie_laby,
            &y_sortie_laby);
  printlaby(txt);

  destX = sortie / WIDTH;
  destY = sortie % WIDTH; // Coordonnées de destination

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      laby[i * HEIGHT + j] = mat[i][j];
    }
  }

  Point start = {startX, startY};
  Point destination = {destX, destY};

  int chemin_noeud[HEIGHT * WIDTH * 2];
  int taille_chemin_noeud;

  algo1(laby, distance, visited, start, destination, dx, dy, directionValues,
        chemin_noeud, &taille_chemin_noeud);

  printf("Nombre de noeuds dans le chemin : %d\n", taille_chemin_noeud);
  for (int i = 0; i < taille_chemin_noeud; i++) {
    printf("%2d -> ", chemin_noeud[i]);
  }
  printf("\n");

  return 0;
}
