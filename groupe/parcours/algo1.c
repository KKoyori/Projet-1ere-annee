#include "algo1.h"
#include "fisher-yate.h"
#include "tas.h"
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
                    int laby[MAX_SIZE][MAX_SIZE], Point destination) {
  // Réinitialisation des distances
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      distance[i][j] = INT_MAX;
    }
  }

  // Initialisation de la distance de la destination
  distance[destination.x][destination.y] = 0;

  bool hasUpdated;
  do {
    hasUpdated = false;

    for (int x = 0; x < HEIGHT; x++) {
      for (int y = 0; y < WIDTH; y++) {
        // Si la cellule est encore "inaccessible", on passe
        if (distance[x][y] == INT_MAX) {
          continue;
        }

        // Vérifier chaque direction
        for (int d = 0; d < 4; d++) {
          int nx = x + dx[d];
          int ny = y + dy[d];

          // Vérifier les coordonnées valides et les murs
          if (isValid(nx, ny) &&
              !(laby[x][y] &
                directionValues[d])) { // Pas de mur dans la direction
            int nouvelle_distance = distance[x][y] + 1;

            // Mettre à jour si une distance plus courte est trouvée
            if (nouvelle_distance < distance[nx][ny]) {
              distance[nx][ny] = nouvelle_distance;
              hasUpdated = true; // Une mise à jour a eu lieu
            }
          }
        }
      }
    }
  } while (hasUpdated);

  // Debug : affichage des distances recalculées
  printf("Distances recalculées (sans tas ni file) :\n");
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (distance[i][j] == INT_MAX) {
        printf("inf ");
      } else {
        printf("%3d ", distance[i][j]);
      }
    }
    printf("\n");
  }
}

Point trouverProchainNoeud(Point noeudCourant, int laby[MAX_SIZE][MAX_SIZE],
                           const int dx[4], const int dy[4],
                           const int directionValues[4],
                           int distance[MAX_SIZE][MAX_SIZE],
                           bool visited[MAX_SIZE][MAX_SIZE]) {
  Point prochainNoeud = {-1, -1};
  int minDistance = INT_MAX;

  // Variable pour vérifier si une case non visitée est disponible
  bool caseNonVisiteeTrouvee = false;

  for (int d = 0; d < 4; d++) {
    int nx = noeudCourant.x + dx[d];
    int ny = noeudCourant.y + dy[d];

    // Vérifier les coordonnées valides et l'absence de mur
    if (isValid(nx, ny) &&
        !(getLabyValue(laby, noeudCourant.x, noeudCourant.y) &
          directionValues[d])) {
      // Si la case n'a pas été visitée
      if (!visited[nx][ny]) {
        caseNonVisiteeTrouvee = true;
        if (distance[nx][ny] < minDistance) {
          minDistance = distance[nx][ny];
          prochainNoeud.x = nx;
          prochainNoeud.y = ny;
        }
      }
      // Sinon, revenir dessus uniquement si aucune autre option
      else if (!caseNonVisiteeTrouvee && distance[nx][ny] < minDistance) {
        minDistance = distance[nx][ny];
        prochainNoeud.x = nx;
        prochainNoeud.y = ny;
      }
    }
  }

  return prochainNoeud;
}

void algo1(int laby[MAX_SIZE][MAX_SIZE], int distance[MAX_SIZE][MAX_SIZE],
           bool visited[MAX_SIZE][MAX_SIZE], Point start, Point destination,
           const int dx[4], const int dy[4], const int directionValues[4],
           int chemin_noeud[HEIGHT * WIDTH * 2], int *taille_chemin_noeud,
           int matrice[MAX_SIZE][MAX_SIZE]) {
  initDist(destination, distance, visited);

  Point noeudCourant = start;

  matrice[noeudCourant.x][noeudCourant.y] =
      laby[noeudCourant.x][noeudCourant.y];
  for (int i = 0; i < HEIGHT; i++) { // debug matrice
    for (int j = 0; j < WIDTH; j++) {
      printf("%2d ", matrice[i][j]);
    }
    printf("\n");
  }
  calculDistInit(dx, dy, directionValues, distance, matrice, destination);
  for (int i = 0; i < HEIGHT; i++) { // debug distances
    for (int j = 0; j < WIDTH; j++) {
      printf("%2d ", distance[i][j]);
    }
    printf("\n");
  }

  printf("Commencement aux coordonnées: (%d, %d)\n", noeudCourant.x,
         noeudCourant.y);
  int taille = 1;
  chemin_noeud[taille - 1] = noeudCourant.x * WIDTH + noeudCourant.y;

  while (noeudCourant.x != destination.x || noeudCourant.y != destination.y) {
    visited[noeudCourant.x][noeudCourant.y] = true;
    Point prochainNoeud = trouverProchainNoeud(
        noeudCourant, matrice, dx, dy, directionValues, distance, visited);
    if (prochainNoeud.x == -1 && prochainNoeud.y == -1) {
      printf("Pas de chemin trouvé jusqu'à la destination.\n");
      return;
    }
    noeudCourant = prochainNoeud;
    printf("Déplacement aux coordonnées: (%d, %d)\n", noeudCourant.x,
           noeudCourant.y);

    matrice[noeudCourant.x][noeudCourant.y] =
        laby[noeudCourant.x][noeudCourant.y];
    printf("debug matrice : \n");
    for (int i = 0; i < HEIGHT; i++) { // debug matrice
      for (int j = 0; j < WIDTH; j++) {
        printf("%2d ", matrice[i][j]);
      }
      printf("\n");
    }
    calculDistInit(dx, dy, directionValues, distance, matrice, destination);
    printf("debug distances : \n");
    for (int i = 0; i < HEIGHT; i++) { // debug distances
      for (int j = 0; j < WIDTH; j++) {
        printf("%2d ", distance[i][j]);
      }
      printf("\n");
    }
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
  int laby[MAX_SIZE][MAX_SIZE];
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
      laby[i][j] = mat[i][j];
    }
  }

  Point start = {startX, startY};
  Point destination = {destX, destY};
  int matrice[MAX_SIZE][MAX_SIZE] = {0};

  /*for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%2d ", matrice[i][j]);
    }
    printf("\n");
  }*/

  int chemin_noeud[HEIGHT * WIDTH * 2];
  int taille_chemin_noeud;

  algo1(laby, distance, visited, start, destination, dx, dy, directionValues,
        chemin_noeud, &taille_chemin_noeud, matrice);

  printf("Nombre de noeuds dans le chemin : %d\n", taille_chemin_noeud);
  for (int i = 0; i < taille_chemin_noeud; i++) {
    printf("%2d -> ", chemin_noeud[i]);
  }
  printf("\n");

  return 0;
}
