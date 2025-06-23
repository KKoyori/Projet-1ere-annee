#include "fisher-yate.h"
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

// Fonction pour vérifier si un sommet est déjà dans le tas min
int est_dans_tas(TasMin *tas, int sommet) {
  for (int i = 0; i < tas->taille; i++) {
    if (tas->tab[i] == sommet) {
      return 1;
    }
  }
  return 0;
}

void Dijkstra(graphe G, int sommets[HEIGHT * WIDTH], int som_dep) {
  TasMin tas;
  tas.taille = 0;

  int distance[HEIGHT * WIDTH];
  int predecesseur[HEIGHT * WIDTH];

  // Initialisation des distances et prédécesseurs
  for (int i = 0; i < HEIGHT * WIDTH; i++) {
    distance[i] = TAS_TAILLE_MAX;
    predecesseur[i] = -1;
  }

  // Distance au sommet de départ est 0
  distance[som_dep] = 0;

  // Ajouter le sommet de départ au tas min
  inserer(&tas, som_dep);

  while (tas.taille > 0) {
    // Extraire le sommet avec la plus petite distance
    int sommet_courant = extraire_min(&tas);

    // Parcourir les arêtes connectées au sommet courant
    for (int i = 0; i < G.nb_arete; i++) {
      arete e = G.aretes[i];

      // Vérifier si l'arête est incidente au sommet courant
      if (e.x1 == sommet_courant || e.x2 == sommet_courant) {
        int voisin = (e.x1 == sommet_courant) ? e.x2 : e.x1;

        // Relaxation de l'arête
        if (distance[sommet_courant] + e.weight < distance[voisin]) {
          distance[voisin] = distance[sommet_courant] + e.weight;
          predecesseur[voisin] = sommet_courant;

          // Ajouter ou mettre à jour le voisin dans le tas min
          if (!est_dans_tas(&tas, voisin)) {
            inserer(&tas, voisin);
          }
        }
      }
    }
  }

  // Affichage des résultats
  printf("Distances depuis le sommet de départ %d :\n", som_dep);
  afficher_tab(distance);

  printf("\nPrédecesseurs :\n");
  afficher_tab(predecesseur);
}

int main() {
  srand(time(NULL));

  arete aretes[HEIGHT * WIDTH * 2];

  int nb_ar = 0;
  int matrice[WIDTH][HEIGHT];
  char laby[2 * HEIGHT + 1][2 * WIDTH + 1];
  int sortie = 0;

  crea_laby(laby, aretes, &nb_ar, matrice, &sortie);

  int sommets[HEIGHT * WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      sommets[i * WIDTH + j] = i * WIDTH + j;
    }
  }

  graphe G = init_graphe(nb_ar, aretes);
  Dijkstra(G, sommets, sommets[0]);

  return 0;
}