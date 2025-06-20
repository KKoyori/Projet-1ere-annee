#include "fisher-yate.c"
#include "tas.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void Dijkstra() { int i = 0; }

int main() {
  srand(time(NULL));

  arete aretes[HEIGHT * WIDTH *
               2]; // PEUT AVOIR UN PROBLEME PAR RAPPORT A LA TAILLE :
                   // NORMALEMENT laby n*p -> (n-1)*p + (p-1)*n

  int nb_ar = 0;

  int matrice[WIDTH][HEIGHT];

  char laby[2 * HEIGHT + 1][2 * WIDTH + 1];

  // remplir_matrice(matrice);
  // afficher_matrice(matrice); // on a bien tout = 15

  crea_laby(laby, aretes, &nb_ar, matrice);

  // printf("%d\n", nb_ar);

  for (int i = 0; i < nb_ar; i++) {
    afficher_arete(aretes[i]);
    printf("\n");
  }

  // afficher_matrice(matrice);

  printf("Labyrinthe :\n");

  // printlaby(laby);

  return 0;
}
