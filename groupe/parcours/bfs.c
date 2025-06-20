#include "fisher-yate.c"
#include "graphe_couple.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10  // Largeur du labyrinthe
#define HEIGHT 10 // Hauteur du labyrinthe

#define TAILLE_MAX 10
#define NB_MAX_ARETES (TAILLE_MAX * (TAILLE_MAX - 1) / 2)

int coord_to_index(int x, int y) { return y * WIDTH + x; }

void ecrire_graphviz_couple(const char *filename, arete aretes[], int nb_ar) {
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

  // on affiche le graphe obtenu
  printf("Liste des arêtes du graphe :\n");
  for (int i = 0; i < nb_ar; i++) {
    printf("(%d %d) - (%d %d)\n", aretes[i].x1, aretes[i].y1, aretes[i].x2,
           aretes[i].y2);
  }
  printf("Nombre d'arêtes : %d\n", nb_ar);

  printf("%d\n", nb_ar);

  ecrire_graphviz_couple("graph_couple.dot", aretes, nb_ar);
  return 0;
}