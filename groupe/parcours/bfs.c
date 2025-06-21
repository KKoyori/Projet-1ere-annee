#include "bfs.h"
#include "fisher-yate.h"
#include "graphe_couple.h"
#include "queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10  // Largeur du labyrinthe
#define HEIGHT 10 // Hauteur du labyrinthe

#define TAILLE_MAX 10
#define NB_MAX_ARETES (TAILLE_MAX * (TAILLE_MAX - 1) / 2)

int coord_to_index(int x, int y) { return x * WIDTH + y; }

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

int *bfs_to_sortie(int aretes[][2], int nb_ar, int numeroSortie,
                   int noeudJoueur) {
  // Renvoie le tableau des noeuds à partir du joueur jusqu'à la sortie
  int noeud_courant = noeudJoueur;
  int *distances = bfs(aretes, nb_ar, numeroSortie);

  int *chemin = malloc(WIDTH * HEIGHT * sizeof(int));
  int longueurChemin = 0;
  chemin[0] = noeud_courant; // On commence par le noeud du joueur
  longueurChemin++;
  while (noeud_courant != numeroSortie) {
    int min_distance =
        WIDTH * HEIGHT; // Une valeur plus grande que la distance maximale
    int prochain_noeud = -1;

    for (int i = 0; i < nb_ar; i++) {
      if (aretes[i][0] == noeud_courant || aretes[i][1] == noeud_courant) {
        int voisin;
        if (aretes[i][0] == noeud_courant) {
          voisin = aretes[i][1];
        } else {
          voisin = aretes[i][0];
        }

        if (distances[voisin] >= 0 && distances[voisin] < min_distance) {
          min_distance = distances[voisin];
          prochain_noeud = voisin;
        }
      }
    }

    if (prochain_noeud == -1) { // Pas de chemin trouvé
      break;
    }

    chemin[longueurChemin++] = prochain_noeud;
    noeud_courant = prochain_noeud;
  }

  return chemin;
}

// Fonction principale
int *bfs_from_laby(arete aretes[], int nb_ar, int numeroSortie) {
  int aretes_int[HEIGHT * WIDTH * 2][2]; // Taille maximale
  for (int i = 0; i < nb_ar; i++) {
    aretes_int[i][0] = coord_to_index(aretes[i].x1, aretes[i].y1);
    aretes_int[i][1] = coord_to_index(aretes[i].x2, aretes[i].y2);
  }
  return bfs(aretes_int, nb_ar, numeroSortie);
}