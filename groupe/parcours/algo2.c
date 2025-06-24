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

// Fonction pour créer un nouveau nœud de pile
pileNoeud *creerPileNoeud(int x, int y) {
  pileNoeud *nvNoeud = (pileNoeud *)malloc(sizeof(pileNoeud));
  nvNoeud->point.x = x;
  nvNoeud->point.y = y;
  nvNoeud->next = NULL;
  return nvNoeud;
}

// Fonction pour empiler un nœud
void empiler(pileNoeud **top, int x, int y) {
  pileNoeud *nvNoeud = creerPileNoeud(x, y);
  nvNoeud->next = *top;
  *top = nvNoeud;
}

// Fonction pour dépiler un nœud
Point depiler(pileNoeud **top) {
  if (*top == NULL) {
    Point emptyPoint = {-1, -1};
    return emptyPoint;
  }
  pileNoeud *temp = *top;
  Point pointDepile = temp->point;
  *top = (*top)->next;
  free(temp);
  return pointDepile;
}

// Fonction pour vérifier si un point a déjà été visité
bool isVisited(bool **visited, int x, int y) { return visited[x][y]; }

// Fonction pour marquer un point comme visité
void markVisited(bool **visited, int x, int y) { visited[x][y] = true; }

// Fonction principale de l'algorithme
void algo2(int *maze, int width, int height, int startX, int startY, int destX,
           int destY) {
  bool **visited = (bool **)malloc(height * sizeof(bool *));
  for (int i = 0; i < height; i++) {
    visited[i] = (bool *)malloc(width * sizeof(bool));
    for (int j = 0; j < width; j++) {
      visited[i][j] = false;
    }
  }

  pileNoeud *stack = NULL;
  empiler(&stack, startX, startY);
  markVisited(visited, startX, startY);

  int directions[4][2] = {
      {1, 0}, {0, 1}, {-1, 0}, {0, -1}}; // Bas, Droite, Haut, Gauche

  while (stack != NULL) {
    Point pointCourrant = depiler(&stack);
    printf("Position actuelle : (%d, %d)\n", pointCourrant.x, pointCourrant.y);

    if (pointCourrant.x == destX && pointCourrant.y == destY) {
      printf("Destination atteinte : (%d, %d)\n", destX, destY);
      break;
    }

    bool moved = false;
    for (int i = 0; i < 4; i++) {
      int nx = pointCourrant.x + directions[i][0];
      int ny = pointCourrant.y + directions[i][1];

      if (nx >= 0 && nx < height && ny >= 0 && ny < width &&
          !isVisited(visited, nx, ny)) {
        int walls = maze[pointCourrant.x * width + pointCourrant.y];
        int neighborWalls = maze[nx * width + ny];
        bool canPass = false;

        switch (i) {
        case 0: // Bas
          canPass = !(walls & 4) && !(neighborWalls & 1);
          break;
        case 1: // Droite
          canPass = !(walls & 2) && !(neighborWalls & 8);
          break;
        case 2: // Haut
          canPass = !(walls & 1) && !(neighborWalls & 4);
          break;
        case 3: // Gauche
          canPass = !(walls & 8) && !(neighborWalls & 2);
          break;
        }

        if (canPass) {
          empiler(&stack, pointCourrant.x,
                  pointCourrant.y); // Empiler la position actuelle
          empiler(&stack, nx, ny);  // Empiler la nouvelle position
          markVisited(visited, nx, ny);
          moved = true;
          break; // Sortir de la boucle pour explorer la nouvelle position
        }
      }
    }

    if (!moved && stack != NULL) {
      // Si aucun mouvement n'est possible, revenir en arrière
      Point previousPoint = depiler(&stack);
      printf("Backtracking à la position: (%d, %d)\n", previousPoint.x,
             previousPoint.y);
      empiler(&stack, previousPoint.x,
              previousPoint.y); // Réempiler pour continuer l'exploration
    }
  }

  if (stack == NULL) {
    printf("Destination pas atteignable.\n");
  }

  // Libérer la mémoire
  for (int i = 0; i < height; i++) {
    free(visited[i]);
  }
  free(visited);
}

int main() {
  srand(time(NULL));

  // printf("%d\n", WIDTH);
  // printf("%d\n", HEIGHT);

  int matrice[HEIGHT * WIDTH];
  int mat[HEIGHT][WIDTH];
  remplir_matrice(mat);
  char laby[2 * HEIGHT + 1][2 * WIDTH + 1];
  int sortie;
  arete aretes[HEIGHT * WIDTH * 2];
  int nb_aretes;
  int destX, destY;

  crea_laby(laby, aretes, &nb_aretes, mat, &sortie, 0, 0);

  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      matrice[i * WIDTH + j] = mat[i][j];
    }
  }

  /*for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%2d ", matrice[i * WIDTH + j]);
    }
    printf("\n");
  }*/

  int startX = 0, startY = 0; // Coordonnées de départ
  destX = sortie / WIDTH;
  destY = sortie % WIDTH; // Coordonnées de destination

  printlaby(laby);

  /*printf("noeud : %d \n", sortie);
  printf("coordonnées : (%d %d)\n", destX, destY);*/

  algo2(matrice, WIDTH, HEIGHT, startX, startY, destX, destY);

  return 0;
}
