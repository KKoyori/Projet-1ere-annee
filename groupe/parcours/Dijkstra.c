#include "fisher-yate.c"
#include "tas.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
  int nb_arete;
  arete *aretes;
} graphe;

graphe init_graphe(int nb_arete, arete aretes[nb_arete]) {
  graphe G;
  G.nb_arete = nb_arete;
  G.aretes = aretes;
  return G;
}

void afficher_tab(int tab[HEIGHT * WIDTH]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%d ", tab[i * WIDTH + j]);
    }
    printf("\n");
  }
}

// faire une fonction trouve min dans le tableau d'arêtes si !=est_dans(tasmin)

void Dijkstra(graphe G, int sommets[HEIGHT * WIDTH], int som_dep) {
  TasMin tas;
  tas.taille = 0;
  int predecesseur[HEIGHT * WIDTH];
  int distance[HEIGHT * WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      distance[i * WIDTH + j] = -1;
      predecesseur[i * WIDTH + j] = i * WIDTH + j;
    }
  }
  // afficher_tab(distance);
  // afficher_tab(predecesseur);
  distance[som_dep] = 0;
  while (tas.taille != (HEIGHT * WIDTH)) {
    // choisir un sommet a hors de P de plus petite distance d[a]
    break;
  }
}

int main() {
  srand(time(NULL));

  arete aretes[HEIGHT * WIDTH *
               2]; // PEUT AVOIR UN PROBLEME PAR RAPPORT A LA TAILLE :
                   // NORMALEMENT laby n*p -> (n-1)*p + (p-1)*n

  int nb_ar = 0;

  int matrice[WIDTH][HEIGHT];

  char laby[2 * HEIGHT + 1][2 * WIDTH + 1];

  crea_laby(laby, aretes, &nb_ar, matrice);

  /*for (int i = 0; i < nb_ar; i++) {
    afficher_arete(aretes[i]);
    printf("\n");
  }*/

  int sommets[HEIGHT * WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      sommets[i * WIDTH + j] = i * WIDTH + j;
      // printf("%d ", sommets[i * WIDTH + j]);
    }
    // printf("\n");
  }

  graphe G = init_graphe(nb_ar, aretes);
  Dijkstra(G, sommets, sommets[0]);

  // printlaby(laby);

  return 0;
}
