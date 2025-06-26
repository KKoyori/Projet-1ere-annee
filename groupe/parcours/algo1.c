#include "algo1.h"
#include "fisher-yate.h"
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

bool isValid(int x, int y)
{
  return x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH;
}

int getLabyValue(int *laby, int x, int y) { return laby[x * HEIGHT + y]; }

void initDist(Point destination, int *distance)
{
  for (int i = 0; i < HEIGHT; i++)
  {
    for (int j = 0; j < WIDTH; j++)
    {
      distance[i * HEIGHT + j] = INT_MAX;
    }
  }
  distance[destination.x * WIDTH + destination.y] = 0;
}

void initializeVisited(bool *visited)
{
  for (int i = 0; i < HEIGHT; i++)
  {
    for (int j = 0; j < WIDTH; j++)
    {
      visited[i * HEIGHT + j] = false;
    }
  }
}

void calculDist(const int dx[4], const int dy[4], const int directionValues[4],
                int *distance, int *laby)
{
  bool updated;
  do
  {
    updated = false;
    for (int x = 0; x < HEIGHT; x++)
    {
      for (int y = 0; y < WIDTH; y++)
      {
        if (distance[x * WIDTH + y] != INT_MAX)
        {
          for (int d = 0; d < 4; d++)
          {
            int nx = x + dx[d];
            int ny = y + dy[d];
            if (isValid(nx, ny) &&
                !(getLabyValue(laby, x, y) & directionValues[d]))
            {
              int nvlDistance = distance[x * WIDTH + y] + 1;
              if (nvlDistance < distance[nx * WIDTH + ny])
              {
                distance[nx * WIDTH + ny] = nvlDistance;
                updated = true;
              }
            }
          }
        }
      }
    }
  } while (updated);
}

void updateMatrice(int *matrice_decouverte, Point noeudCourant)
{
  int i = noeudCourant.x;
  int j = noeudCourant.y;
  if (isValid(i - 1, j) && (matrice_decouverte[i * HEIGHT + j] & 1) &&
      !(matrice_decouverte[(i - 1) * HEIGHT + j] & 4))
  {
    matrice_decouverte[(i - 1) * HEIGHT + j] += 4;
  }
  if (isValid(i, j + 1) && (matrice_decouverte[i * HEIGHT + j] & 2) &&
      !(matrice_decouverte[i * HEIGHT + (j + 1)] & 8))
  {
    matrice_decouverte[i * HEIGHT + (j + 1)] += 8;
  }
  if (isValid(i + 1, j) && (matrice_decouverte[i * HEIGHT + j] & 4) &&
      !(matrice_decouverte[(i + 1) * HEIGHT + j] & 1))
  {
    matrice_decouverte[(i + 1) * HEIGHT + j] += 1;
  }
  if (isValid(i, j - 1) && (matrice_decouverte[i * HEIGHT + j] & 8) &&
      !(matrice_decouverte[i * HEIGHT + (j - 1)] & 2))
  {
    matrice_decouverte[i * HEIGHT + (j - 1)] += 2;
  }
}

Point trouverProchainNoeud(int *laby, int *distance, Point noeudCourant,
                           const int dx[4], const int dy[4],
                           const int directionValues[4])
{
  Point prochainNoeud = {-1, -1};
  int minDistance = INT_MAX;
  for (int d = 0; d < 4; d++)
  {
    int nx = noeudCourant.x + dx[d];
    int ny = noeudCourant.y + dy[d];
    if (isValid(nx, ny) &&
        !(getLabyValue(laby, noeudCourant.x, noeudCourant.y) &
          directionValues[d]))
    {
      if (distance[nx * HEIGHT + ny] < minDistance)
      {
        minDistance = distance[nx * HEIGHT + ny];
        prochainNoeud.x = nx;
        prochainNoeud.y = ny;
      }
    }
  }
  return prochainNoeud;
}

void algo1(int *laby, int *matrice_decouverte, Point start, Point destination,
           const int dx[4], const int dy[4], const int directionValues[4],
           int chemin_noeud[HEIGHT * WIDTH * 2], int *taille_chemin_noeud)
{
  bool *visited = (bool *)malloc(HEIGHT * WIDTH * sizeof(bool));
  initializeVisited(visited);
  // initDist(destination, distance);
  // calculDist(dx, dy, directionValues, distance, laby);

  Point noeudCourant = start;
  // printf("Commencement aux coordonnées: (%d, %d)\n", noeudCourant.x,
  //       noeudCourant.y);
  int taille = 0;
  // chemin_noeud[taille - 1] = noeudCourant.x * WIDTH + noeudCourant.y;

  while (noeudCourant.x != destination.x || noeudCourant.y != destination.y)
  {
    int *distance = (int *)malloc(WIDTH * HEIGHT * sizeof(int));
    int *parents = (int *)malloc(WIDTH * HEIGHT * sizeof(int));
    initDist(destination, distance);
    matrice_decouverte[noeudCourant.x * HEIGHT + noeudCourant.y] =
        laby[noeudCourant.x * HEIGHT + noeudCourant.y];
    updateMatrice(matrice_decouverte, noeudCourant);
    calculDist(dx, dy, directionValues, distance, matrice_decouverte);
    Point prochainNoeud = trouverProchainNoeud(
        matrice_decouverte, distance, noeudCourant, dx, dy, directionValues);
    chemin_noeud[taille] = noeudCourant.x * WIDTH + noeudCourant.y;
    taille++;
    if (prochainNoeud.x == -1 && prochainNoeud.y == -1)
    {
      // printf("Pas de chemin trouvé jusqu'à la destination.\n");
      return;
    }
    noeudCourant = prochainNoeud;
    // printf("Déplacement aux coordonnées: (%d, %d)\n", noeudCourant.x,
    // noeudCourant.y);
    free(distance);
    free(parents);
  }
  // printf("Destination atteinte aux coordonnées: (%d, %d)\n", noeudCourant.x,
  // noeudCourant.y);
  chemin_noeud[taille] = noeudCourant.x * WIDTH + noeudCourant.y;
  taille++;
  free(visited);
  *taille_chemin_noeud = taille;
}

/*int main() {

  srand(time(NULL));

  // Directions: haut, droite, bas, gauche
  const int dx[] = {1, 0, -1, 0};
  const int dy[] = {0, 1, 0, -1};
  const int directionValues[] = {
      4, 2, 1, 8}; // Ajusté pour correspondre aux nouvelles directions
  int laby[HEIGHT * WIDTH];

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

  int chemin_noeud[HEIGHT * WIDTH * 4];
  int taille_chemin_noeud;
  int matrice[HEIGHT * WIDTH] = {0};

  algo1(laby, matrice, start, destination, dx, dy, directionValues,
        chemin_noeud, &taille_chemin_noeud);

  printf("Nombre de noeuds dans le chemin : %d\n", taille_chemin_noeud);
  for (int i = 0; i < taille_chemin_noeud; i++) {
    printf("%2d -> ", chemin_noeud[i]);
  }
  printf("\n");

  return 0;
}
*/