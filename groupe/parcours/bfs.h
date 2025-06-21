
#ifndef BFS_H
#define BFS_H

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

int coord_to_index(int x, int y);
void ecrire_graphvizint_couple(const char *filename, arete aretes[], int nb_ar);
int *bfs(int aretes[][2], int nb_ar, int numeroSortie);
int *bfs_from_laby(arete aretes[], int nb_ar, int numeroSortie);
int *chemin_vers_sortie(int *distances, int noeud_depart, int aretes[][2],
                        int nb_ar, int *taille_chemin);

#endif