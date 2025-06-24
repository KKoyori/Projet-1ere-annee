#include "fisher-yate.h"
#include "tas.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int coord_to_index2(int x, int y, int width);
int sont_voisins(int x1, int y1, int x2, int y2);
void afficher_chemin2(int pred[], int source, int cible, int width);
void visualiser_chemin(char laby[2 * HEIGHT + 1][2 * WIDTH + 1], int pred[],
                       int sortie);
void dijkstra(arete aretes[], int nb_aretes, int source, int n_sommets,
              int pred[], int dist[]);
int reconstruire_chemin(int pred[], int source, int cible, int chemin[], int n_max);
