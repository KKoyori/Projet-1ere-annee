#include "fisher-yate.h"
#include "tas.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Convertir coordonnées (x, y) en noeud
int coord_to_index2(int x, int y, int width) { return x * width + y; }

// Vérifier si deux sommets (x1, y1) et (x2, y2) sont voisins dans la grille
int sont_voisins(int x1, int y1, int x2, int y2) {
  int dist = abs(x1 - x2) + abs(y1 - y2);
  return dist == 1;
}

// Afficher le chemin en utilisant les prédécesseurs
void afficher_chemin2(int pred[], int source, int cible, int width) {
  if (cible == source) {
    printf("%d ", source);
    return;
  }
  if (pred[cible] == -1) {
    printf("Pas de chemin trouvé vers %d\n", cible);
    return;
  }

  afficher_chemin2(pred, source, pred[cible], width);
  printf("%d ", cible);
}

int reconstruire_chemin(int pred[], int source, int cible, int chemin[],
                        int n_max) {
  if (pred[cible] == -1 && cible != source)
    return 0; // Pas de chemin

  int temp[n_max];
  int index = 0;
  int curr = cible;

  while (curr != -1 && index < n_max) {
    temp[index++] = curr;
    if (curr == source)
      break;
    curr = pred[curr];
  }

  if (curr != source)
    return 0; // pas de chemin complet

  // Inverser le chemin dans chemin[]
  for (int i = 0; i < index; i++) {
    chemin[i] = temp[index - 1 - i];
  }

  return index;
}

void visualiser_chemin(char laby[2 * HEIGHT + 1][2 * WIDTH + 1], int pred[],
                       int sortie) {
  int curr = sortie;
  int visited[WIDTH * HEIGHT] = {0}; // Marquer les sommets visités

  while (pred[curr] != curr) { // Jusqu'à atteindre l'entrée
    if (visited[curr]) {       // Vérification pour éviter une boucle infinie
      // printf("Erreur : boucle infinie détectée au sommet %d\n", curr);
      return;
    }
    visited[curr] = 1;

    int x1 = curr / WIDTH;
    int y1 = curr % WIDTH;
    int x2 = pred[curr] / WIDTH;
    int y2 = pred[curr] % WIDTH;

    // Marquer le chemin dans le labyrinthe
    laby[2 * x1 + 1][2 * y1 + 1] = 'X'; // Case actuelle
    laby[2 * x2 + 1][2 * y2 + 1] = 'X'; // Case prédécesseur

    // Marquer le passage entre deux cases (mur abattu) si valide
    if (abs(x1 - x2) + abs(y1 - y2) == 1) { // Vérifie qu'ils sont voisins
      laby[(2 * x1 + 1 + 2 * x2 + 1) / 2][(2 * y1 + 1 + 2 * y2 + 1) / 2] = 'X';
    }

    curr = pred[curr]; // Passer au prédécesseur
  }

  // Marquer l'entrée (point de départ)
  int startX = curr / WIDTH;
  int startY = curr % WIDTH;
  laby[2 * startX + 1][2 * startY + 1] = 'X'; // Point de départ
}

// Implémentation de l'algorithme de Dijkstra
void dijkstra(arete aretes[], int nb_aretes, int source, int n_sommets,
              int pred[], int dist[]) {
  int visited[n_sommets];

  // Initialisation
  for (int i = 0; i < n_sommets; i++) {
    dist[i] = INT_MAX;
    pred[i] = -1;
    visited[i] = 0;
  }

  dist[source] = 0;

  for (int i = 0; i < n_sommets; i++) {
    // Trouver le sommet non visité avec la plus petite distance
    int u = -1;
    for (int j = 0; j < n_sommets; j++) {
      if (!visited[j] && (u == -1 || dist[j] < dist[u])) {
        u = j;
      }
    }

    if (dist[u] == INT_MAX)
      break; // Tous les sommets accessibles ont été visités
    visited[u] = 1;

    // calcul de pondération avec les voisins
    for (int k = 0; k < nb_aretes; k++) {
      int u_idx = coord_to_index2(aretes[k].x1, aretes[k].y1, WIDTH);
      int v_idx = coord_to_index2(aretes[k].x2, aretes[k].y2, WIDTH);
      int poids_uv = aretes[k].weight;

      if ((u == u_idx || u == v_idx)) {
        int v = (u == u_idx) ? v_idx : u_idx;

        if (!visited[v] && dist[u] + poids_uv < dist[v]) {
          dist[v] = dist[u] + poids_uv;
          pred[v] = u;
        }
      }
    }
  }
}

/*int main() {
  srand(time(NULL));

  arete aretes[HEIGHT * WIDTH * 2];
  int nb_aretes;
  char laby[2 * HEIGHT + 1][2 * WIDTH + 1];
  int matrice[WIDTH][HEIGHT];
  int sortie;

  int x_sortie_laby;
  int y_sortie_laby;

  crea_laby(laby, aretes, &nb_aretes, matrice, &sortie, 0, 0, &x_sortie_laby,
            &y_sortie_laby);

  int n_sommets = WIDTH * HEIGHT;
  int pred[n_sommets];
  int dist[n_sommets];

  printlaby(laby, x_sortie_laby, y_sortie_laby);

  dijkstra(aretes, nb_aretes, 0, n_sommets, pred, dist);

  // Affichage des distances
  printf("Distances :\n");
  for (int i = 0; i < n_sommets; i++) {
    printf("%d ", dist[i]);
    if ((i + 1) % WIDTH == 0)
      printf("\n");
  }

  // Affichage du chemin de l'entrée à la sortie
  printf("Chemin de l'entrée (0) à la sortie (%d) :\n", sortie);
  afficher_chemin2(pred, 0, sortie, WIDTH);
  printf("\n");

  visualiser_chemin(laby, pred, sortie);
  printlaby(laby, x_sortie_laby, y_sortie_laby);

  return 0;
}
*/