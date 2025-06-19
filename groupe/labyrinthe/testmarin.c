#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

// Murs codés en binaire
#define haut 1
#define droite 2
#define bas 4
#define gauche 8

typedef struct {
  int x1, y1, x2, y2;
} arete;

typedef struct {
  int parent;
  int hauteur;
} part;

void initialiser_partition(part partitions[], int size) {
  for (int i = 0; i < size; i++) {
    partitions[i].parent = i;
    partitions[i].hauteur = 1;
  }
}

int trouver_racine(part partitions[], int i) {
  if (partitions[i].parent != i) {
    partitions[i].parent =
        trouver_racine(partitions, partitions[i].parent); // compression
  }
  return partitions[i].parent;
}

void fusion(part partitions[], int x, int y) {
  int rX = trouver_racine(partitions, x);
  int rY = trouver_racine(partitions, y);

  if (rX == rY)
    return;

  if (partitions[rX].hauteur < partitions[rY].hauteur) {
    partitions[rX].parent = rY;
  } else {
    partitions[rY].parent = rX;
    if (partitions[rX].hauteur == partitions[rY].hauteur) {
      partitions[rX].hauteur++;
    }
  }
}

void fisheryate(arete aretes[], int n) {
  for (int i = n - 1; i > 0; i--) {
    int j = rand() % (i + 1);
    arete temp = aretes[i];
    aretes[i] = aretes[j];
    aretes[j] = temp;
  }
}

void crea_laby(char laby[2 * HEIGHT + 1][2 * WIDTH + 1],
               arete aretes[HEIGHT * WIDTH * 2], int *nb_ar,
               int matrice[HEIGHT][WIDTH]) {

  int nb_arete = 0;

  // Création des arêtes entre cellules voisines
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x < WIDTH - 1)
        aretes[nb_arete++] = (arete){x, y, x + 1, y};
      if (y < HEIGHT - 1)
        aretes[nb_arete++] = (arete){x, y, x, y + 1};
    }
  }

  fisheryate(aretes, nb_arete);

  part partitions[WIDTH * HEIGHT];
  initialiser_partition(partitions, WIDTH * HEIGHT);

  // Initialisation du labyrinthe graphique
  for (int y = 0; y < 2 * HEIGHT + 1; y++) {
    for (int x = 0; x < 2 * WIDTH + 1; x++) {
      laby[y][x] = (y % 2 == 0 || x % 2 == 0) ? '#' : ' ';
    }
  }

  int i = 0;
  while (i < nb_arete) {
    arete e = aretes[i];
    int case1 = e.y1 * WIDTH + e.x1;
    int case2 = e.y2 * WIDTH + e.x2;

    if (trouver_racine(partitions, case1) !=
        trouver_racine(partitions, case2)) {
      fusion(partitions, case1, case2);

      // Supprimer les murs dans la matrice avec des opérations binaires
      if (e.x1 == e.x2) {
        if (e.y1 < e.y2) {
          matrice[e.y1][e.x1] &= ~bas;
          matrice[e.y2][e.x2] &= ~haut;
        } else {
          matrice[e.y1][e.x1] &= ~haut;
          matrice[e.y2][e.x2] &= ~bas;
        }
      } else {
        if (e.x1 < e.x2) {
          matrice[e.y1][e.x1] &= ~droite;
          matrice[e.y2][e.x2] &= ~gauche;
        } else {
          matrice[e.y1][e.x1] &= ~gauche;
          matrice[e.y2][e.x2] &= ~droite;
        }
      }

      // Supprimer le mur dans le rendu ASCII
      if (e.x1 != e.x2) {
        laby[2 * e.y1 + 1][2 * e.x1 + 2] = ' ';
      } else {
        laby[2 * e.y1 + 2][2 * e.x1 + 1] = ' ';
      }
    }

    i++;
  }

  *nb_ar = nb_arete;

  // Créer une sortie aléatoire
  int pos_arete = rand() % 4;
  switch (pos_arete) {
  case 0:
    laby[0][2 * (rand() % WIDTH) + 1] = ' ';
    break;
  case 1:
    laby[2 * HEIGHT][2 * (rand() % WIDTH) + 1] = ' ';
    break;
  case 2:
    laby[2 * (rand() % HEIGHT) + 1][0] = ' ';
    break;
  case 3:
    laby[2 * (rand() % HEIGHT) + 1][2 * WIDTH] = ' ';
    break;
  }
}

void remplir_matrice(int tab[HEIGHT][WIDTH]) {
  for (int y = 0; y < HEIGHT; y++)
    for (int x = 0; x < WIDTH; x++)
      tab[y][x] = 15; // 1111 → tous les murs
}

void afficher_matrice(int tab[HEIGHT][WIDTH]) {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%2d ", tab[y][x]);
    }
    printf("\n");
  }
}

void printlaby(char laby[2 * HEIGHT + 1][2 * WIDTH + 1]) {
  for (int y = 0; y < 2 * HEIGHT + 1; y++) {
    for (int x = 0; x < 2 * WIDTH + 1; x++) {
      printf("%c", laby[y][x]);
    }
    printf("\n");
  }
}

void afficher_labyrinthe_murs(int matrice[HEIGHT][WIDTH]) {
  const char WALL = '#';
  const char SPACE = ' ';
  for (int y = 0; y < HEIGHT; y++) {
    // Ligne des murs du haut
    for (int x = 0; x < WIDTH; x++) {
      // coin en haut à gauche de la case
      printf("%c", WALL);
      // mur en haut ?
      if (matrice[y][x] & haut)
        printf("%c%c", WALL, WALL);
      else
        printf("%c%c", SPACE, SPACE);
    }
    printf("%c\n", WALL); // mur droit final

    // Ligne des murs gauche, espace intérieur et mur droite si dernière case
    for (int x = 0; x < WIDTH; x++) {
      if (matrice[y][x] & gauche)
        printf("%c", WALL);
      else
        printf("%c", SPACE);

      printf("  ");

      if (x == WIDTH - 1) {
        if (matrice[y][x] & droite)
          printf("%c", WALL);
        else
          printf("%c", SPACE);
      }
    }
    printf("\n");
  }

  // Ligne des murs du bas (dernière ligne)
  for (int x = 0; x < WIDTH; x++) {
    printf("%c", WALL);
    if (matrice[HEIGHT - 1][x] & bas)
      printf("%c%c", WALL, WALL);
    else
      printf("%c%c", SPACE, SPACE);
  }
  printf("%c\n", WALL);
}

int main() {
  srand(time(NULL));

  arete aretes[HEIGHT * WIDTH * 2];
  int nb_ar = 0;

  int matrice[HEIGHT][WIDTH];
  char laby[2 * HEIGHT + 1][2 * WIDTH + 1];

  remplir_matrice(matrice);
  crea_laby(laby, aretes, &nb_ar, matrice);

  printf("Matrice des murs (chaque case = somme des bits murs):\n");
  afficher_matrice(matrice);

  printf("\nLabyrinthe généré avec # et espaces:\n");
  printlaby(laby);

  printf("\nLabyrinthe affiché avec des blocs pour les murs :\n");
  afficher_labyrinthe_murs(matrice);

  return 0;
}
