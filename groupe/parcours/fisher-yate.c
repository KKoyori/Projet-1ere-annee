#include "fisher-yate.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void initialiser_partition(part partitions[], int size) {
  for (int i = 0; i < size; i++) {
    partitions[i].parent = i;
    partitions[i].hauteur = 1;
  }
}

int trouver_racine(part partitions[], int i) {
  if (partitions[i].parent != i) {
    return trouver_racine(partitions, partitions[i].parent);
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
  } else if (partitions[rX].hauteur > partitions[rY].hauteur) {
    partitions[rY].parent = rX;
  } else {
    partitions[rY].parent = rX;
    partitions[rX].hauteur++;
  }
}

// Mélange aléatoire des arêtes avec fisher-yate
void fisheryate(arete aretes[], int n) {
  for (int i = n - 1; i > 0; i--) {
    int j = rand() % (i + 1);
    arete temp = aretes[i];
    aretes[i] = aretes[j];
    aretes[j] = temp;
  }
}

int comp_ar(arete a) {
  int x1 = a.x1;
  int y1 = a.y1;
  int x2 = a.x2;
  int y2 = a.y2;
  if (x1 == x2) {
    if (y1 > y2) {
      return 1;
    } else {
      return 0;
    }
  } else {
    if (x1 > x2) {
      return 3;
    } else {
      return 2;
    }
  }
}

int random_in_range(int min, int max) { return min + rand() % (max - min + 1); }

void generer_co_alea(int *x, int *y) {
  // Zones valides pour x
  int x_zone = rand() % 2; // 0 ou 1
  if (x_zone == 0) {
    *x = random_in_range(0, HEIGHT / 3);
  } else {
    *x = random_in_range((HEIGHT / 3) * 2, HEIGHT - 1);
  }

  // Zones valides pour y
  int y_zone = rand() % 2; // 0 ou 1
  if (y_zone == 0) {
    *y = random_in_range(0, WIDTH / 3);
  } else {
    *y = random_in_range((WIDTH / 3) * 2, WIDTH - 1);
  }
}

void crea_laby(char laby[2 * HEIGHT + 1][2 * WIDTH + 1],
               arete aretes[HEIGHT * WIDTH * 2], int *nb_ar,
               int matrice[WIDTH][HEIGHT], int *numero_case_sortie,
               int avec_alpha, float p, int *x_laby_sortie,
               int *y_laby_sortie) {

  int nb_arete = 0;

  // Initialisation des arêtes entre cases adjacentes
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x < WIDTH - 1) { // Arête horizontale
        aretes[nb_arete++] = (arete){x, y, x + 1, y, rand() % 50};
      }
      if (y < HEIGHT - 1) { // Arête verticale
        aretes[nb_arete++] = (arete){x, y, x, y + 1, rand() % 50};
      }
    }
  }

  // Mélanger aléatoirement les arêtes au lieu de trier
  fisheryate(aretes, nb_arete);

  part partitions[WIDTH * HEIGHT];
  initialiser_partition(partitions, WIDTH * HEIGHT);

  // Initialiser le labyrinthe avec des murs partout
  for (int y = 0; y < 2 * HEIGHT + 1; y++) {
    for (int x = 0; x < 2 * WIDTH + 1; x++) {
      laby[y][x] = (y % 2 == 0 || x % 2 == 0) ? '#' : ' ';
    }
  }

  // printlaby(laby);
  // afficher_matrice(matrice);

  int i = 0;

  if (avec_alpha == 0) {
    // Construire l'arbre couvrant (labyrinthe sans cycles) : Kruskal
    while (i != nb_arete) {
      arete e = aretes[i];
      int case1 = e.x1 * WIDTH + e.y1;
      int case2 = e.x2 * WIDTH + e.y2;
      // afficher_arete(e);

      if (trouver_racine(partitions, case1) !=
          trouver_racine(partitions, case2)) { // si pas de la même classe
        fusion(partitions, case1, case2);
        i++;

        int test = comp_ar(e);
        switch (test) {
        case 0:
          matrice[e.x1][e.y1] = matrice[e.x1][e.y1] - 2;
          matrice[e.x2][e.y2] = matrice[e.x2][e.y2] - 8;
          break;
        case 1:
          matrice[e.x1][e.y1] = matrice[e.x1][e.y1] - 8;
          matrice[e.x2][e.y2] = matrice[e.x2][e.y2] - 2;
          break;
        case 2:
          matrice[e.x1][e.y1] = matrice[e.x1][e.y1] - 4;
          matrice[e.x2][e.y2] = matrice[e.x2][e.y2] - 1;
          break;
        case 3:
          matrice[e.x1][e.y1] = matrice[e.x1][e.y1] - 1;
          matrice[e.x2][e.y2] = matrice[e.x2][e.y2] - 4;
          break;
        }

        // Supprimer le mur entre les deux cellules
        if (e.y1 != e.y2) { // Mur horizontal à enlever
          laby[2 * e.x1 + 1][2 * e.y1 + 2] = ' ';
        } else { // Mur vertical à enlever
          laby[2 * e.x1 + 2][2 * e.y1 + 1] = ' ';
        }
      } else {
        aretes[i] = aretes[nb_arete - 1];
        nb_arete--;
      }
      // printlaby(laby);
      // afficher_matrice(matrice);
    }
  } else {
    while (i != nb_arete) {
      arete e = aretes[i];
      int case1 = e.x1 * WIDTH + e.y1;
      int case2 = e.x2 * WIDTH + e.y2;
      float alpha = (float)rand() / RAND_MAX;

      if (trouver_racine(partitions, case1) !=
              trouver_racine(partitions, case2) ||
          alpha < p) { // si pas de la même classe
        fusion(partitions, case1, case2);
        i++;

        int test = comp_ar(e);
        switch (test) {
        case 0:
          matrice[e.x1][e.y1] = matrice[e.x1][e.y1] - 2;
          matrice[e.x2][e.y2] = matrice[e.x2][e.y2] - 8;
          break;
        case 1:
          matrice[e.x1][e.y1] = matrice[e.x1][e.y1] - 8;
          matrice[e.x2][e.y2] = matrice[e.x2][e.y2] - 2;
          break;
        case 2:
          matrice[e.x1][e.y1] = matrice[e.x1][e.y1] - 4;
          matrice[e.x2][e.y2] = matrice[e.x2][e.y2] - 1;
          break;
        case 3:
          matrice[e.x1][e.y1] = matrice[e.x1][e.y1] - 1;
          matrice[e.x2][e.y2] = matrice[e.x2][e.y2] - 4;
          break;
        }

        // Supprimer le mur entre les deux cellules
        if (e.y1 != e.y2) { // Mur horizontal à enlever
          laby[2 * e.x1 + 1][2 * e.y1 + 2] = ' ';
        } else { // Mur vertical à enlever
          laby[2 * e.x1 + 2][2 * e.y1 + 1] = ' ';
        }
      } else {
        aretes[i] = aretes[nb_arete - 1];
        nb_arete--;
      }
      // printlaby(laby);
      // afficher_matrice(matrice);
    }
  }

  *nb_ar = nb_arete;

  /*int x_sortie;
  int y_sortie;
  int rdm;
  int pos_arete = rand() % 4; // 0: haut, 1: bas, 2: gauche, 3: droite
  switch (pos_arete) {
  case 0: // Sortie en haut
    rdm = 2 * (rand() % WIDTH) + 1;
    laby[0][rdm] = ' ';
    x_sortie = 0;
    y_sortie = rdm;
    break;
  case 1: // Sortie en bas
    rdm = 2 * (rand() % WIDTH) + 1;
    laby[2 * HEIGHT][rdm] = ' ';
    x_sortie = 2 * HEIGHT;
    y_sortie = rdm;
    break;
  case 2: // Sortie à gauche
    rdm = 2 * (rand() % HEIGHT) + 1;
    laby[rdm][0] = ' ';
    x_sortie = rdm;
    y_sortie = 0;
    break;
  case 3: // Sortie à droite
    rdm = 2 * (rand() % HEIGHT) + 1;
    laby[rdm][2 * WIDTH] = ' ';
    x_sortie = rdm;
    y_sortie = 2 * WIDTH;
    break;
  }
  // printf("Coordonnées sortie laby : (%d %d)\n", x_sortie, y_sortie);
  *x_laby_sortie = x_sortie;
  *y_laby_sortie = y_sortie;

  if (x_sortie == 0) {
    y_sortie = (y_sortie / 2);
    matrice[x_sortie][y_sortie] = matrice[x_sortie][y_sortie] - 1;
  } else if (x_sortie == 2 * HEIGHT) {
    x_sortie = HEIGHT - 1;
    y_sortie = (y_sortie / 2);
    matrice[x_sortie][y_sortie] = matrice[x_sortie][y_sortie] - 4;
  } else if (y_sortie == 0) {
    x_sortie = (x_sortie / 2);
    matrice[x_sortie][y_sortie] = matrice[x_sortie][y_sortie] - 8;
  } else {
    y_sortie = WIDTH - 1;
    x_sortie = (x_sortie / 2);
    matrice[x_sortie][y_sortie] = matrice[x_sortie][y_sortie] - 2;
  }
  // printf("Coordonnées sortie matrice : (%d %d)\n", x_sortie, y_sortie);
  *numero_case_sortie = x_sortie * WIDTH + y_sortie;*/

  int x;
  int y;
  generer_co_alea(&x, &y);
  // printf("x = %d\n", x);
  // printf("y = %d\n", y);
  *x_laby_sortie = x * 2 + 1;
  *y_laby_sortie = y * 2 + 1;
  *numero_case_sortie = x * WIDTH + y;
}

void printlaby(char laby[2 * HEIGHT + 1][2 * WIDTH + 1], int x_sortie,
               int y_sortie) {
  for (int x = 0; x < 2 * HEIGHT + 1; x++) {
    for (int y = 0; y < 2 * WIDTH + 1; y++) {
      if (x == x_sortie && y == y_sortie) {
        printf("S");
      } else if (laby[x][y] == '#') {
        printf("█"); // Mur
        // printf("x");
      } else if ((x == 0 && y == 30) || (x == 1 && y == 0)) {
        printf("█");
      } else if (laby[x][y] == ('X')) {
        printf("X");
      } else {
        printf(" "); // Passage
      }
    }
    printf("\n");
  }
}

void remplir_matrice(int tab[WIDTH][HEIGHT]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      tab[i][j] = 15;
    }
  }
}

void afficher_matrice(int tab[WIDTH][HEIGHT]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%2d ", tab[i][j]);
    }
    printf("\n");
  }
}

void afficher_arete(arete a) {
  printf("(%d %d) - (%d %d) : %d \n", a.x1, a.y1, a.x2, a.y2, a.weight);
}

/*int main() {
  srand(time(NULL));
  char laby[2 * HEIGHT + 1][2 * WIDTH + 1];
  arete aretes[HEIGHT * WIDTH * 2];
  int nb_ar;
  int matrice[WIDTH][HEIGHT];
  remplir_matrice(matrice);
  int numero_case_sortie;
  int x;
  int y;
  crea_laby(laby, aretes, &nb_ar, matrice, &numero_case_sortie, 0, 0, &x, &y);
  printlaby(laby, x, y);
  printf("\n");
  printf("%d\n", numero_case_sortie);
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%2d ", matrice[i][j]);
    }
    printf("\n");
  }
  return 0;
}*/
