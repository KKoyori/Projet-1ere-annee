#include "fisher-yate.c"
#include "graphe_couple.h"
#include "queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10  // Largeur du labyrinthe
#define HEIGHT 10 // Hauteur du labyrinthe

#define TAILLE_MAX 10
#define NB_MAX_ARETES (TAILLE_MAX * (TAILLE_MAX - 1) / 2)

int coord_to_index(int x, int y) { return y * WIDTH + x; }

void ecrire_graphvizint_couple(const char *filename, arete aretes[],
                               int nb_ar) {
  FILE *f = fopen(filename, "w");
  if (!f) {
    perror("Erreur ouverture fichier .dot");
    exit(EXIT_FAILURE);
  }

  fprintf(f, "graph Labyrinthe {\n");
  fprintf(f, "  node [shape=circle];\n");

  for (int i = 0; i < HEIGHT * WIDTH; i++) {
    fprintf(f, "  %d;\n", i);
  }

  for (int i = 0; i < nb_ar; i++) {
    int a = coord_to_index(aretes[i].x1, aretes[i].y1);
    int b = coord_to_index(aretes[i].x2, aretes[i].y2);
    fprintf(f, "  %d -- %d;\n", a, b);
  }

  fprintf(f, "}\n");
  fclose(f);

  char cmd[128];
  snprintf(cmd, sizeof(cmd), "dot -Tpng %s -o graph_couple.png", filename);
  system(cmd);
}

int *bfs(int aretes[][2], int nb_ar, int numeroSortie) {
  int noeud_courant = numeroSortie;
  queue *q = queueCreate();
  queueAdd(q, noeud_courant);
  int *visites = calloc(WIDTH * HEIGHT, sizeof(int));
  visites[noeud_courant] = 1;
  int *distances = calloc(WIDTH * HEIGHT, sizeof(int));
  // Initialisation des distances à -1
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    distances[i] = -1;
  }
  distances[noeud_courant] = 0;

  while (!queueIsEmpty(q)) {
    noeud_courant = queueGet(q);
    queueRemove(q);
    for (int i = 0; i < nb_ar; i++) { // On parcourt les voisins
      if (aretes[i][0] == noeud_courant || aretes[i][1] == noeud_courant) {
        int voisin;
        if (aretes[i][0] == noeud_courant) {
          voisin = aretes[i][1];
        } else {
          voisin = aretes[i][0];
        }

        if (!visites[voisin]) {
          visites[voisin] = 1;
          distances[voisin] = distances[noeud_courant] + 1;
          queueAdd(q, voisin);
        }
      }
    }
  }
  free(visites);
  queueDestroy(q);
  return distances;
}

int main() {
  srand(time(NULL));

  arete aretes[HEIGHT * WIDTH *
               2]; // PEUT AVOIR UN PROBLEME PAR RAPPORT A LA TAILLE :
                   // NORMALEMENT laby n*p -> (n-1)*p + (p-1)*n

  int nb_ar = 0;

  int matrice[WIDTH][HEIGHT];

  char laby[2 * HEIGHT + 1][2 * WIDTH + 1];

  remplir_matrice(matrice);
  // afficher_matrice(matrice); // on a bien tout = 15

  crea_laby(laby, aretes, &nb_ar, matrice);
  // int nb_noeuds = WIDTH * HEIGHT;
  afficher_matrice(matrice);
  printf("Labyrinthe :\n");
  printlaby(laby);
  // on affiche le graphe obtenu

  printf("Liste des arêtes du graphe :\n");
  for (int i = 0; i < nb_ar; i++) {
    printf("(%d %d) - (%d %d)\n", aretes[i].x1, aretes[i].y1, aretes[i].x2,
           aretes[i].y2);
  }
  printf("Nombre d'arêtes : %d\n", nb_ar);

  ecrire_graphvizint_couple("graph_couple.dot", aretes, nb_ar);

  int aretes_int[HEIGHT * WIDTH * 2][2]; // Taille maximale
  for (int i = 0; i < nb_ar; i++) {
    aretes_int[i][0] = coord_to_index(aretes[i].x1, aretes[i].y1);
    aretes_int[i][1] = coord_to_index(aretes[i].x2, aretes[i].y2);
  }

  int numeroSortie =
      coord_to_index(aretes[0].x2, aretes[0].y2); // LES 0 À MODIFIER
  int *distances = bfs(aretes_int, nb_ar, numeroSortie);

  printf("Distances depuis la sortie (%d, %d) :\n", aretes[0].x2, aretes[0].y2);
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    if (distances[i] != -1) {
      printf("Noeud %d : distance = %d\n", i, distances[i]);
    } else {
      printf("Noeud %d : non accessible\n", i);
    }
  }
  return 0;
}