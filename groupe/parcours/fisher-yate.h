#ifndef FISHER_YATE_H
#define FISHER_YATE_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 15  // Largeur du labyrinthe
#define HEIGHT 15 // Hauteur du labyrinthe

#define TILE_SIZE 96

#define haut 1
#define droite 2
#define bas 4
#define gauche 8

typedef struct {
  int x1, y1, x2, y2; // Coordonnées des cases connectées par l'arête
  int weight;         // Poids de l'arête
} arete;

typedef struct {
  int parent;
  int hauteur;
} part;

void initialiser_partition(part partitions[], int size);
int trouver_racine(part partitions[], int i);
void fusion(part partitions[], int x, int y);
void fisheryate(arete aretes[], int n);
int comp_ar(arete a);
void crea_laby(char laby[2 * HEIGHT + 1][2 * WIDTH + 1],
               arete aretes[HEIGHT * WIDTH * 2], int *nb_ar,
               int matrice[WIDTH][HEIGHT], int *numero_case_sortie,
               int avec_alpha, float p, int *x_laby_sortie, int *y_laby_sortie);
void printlaby(char laby[2 * HEIGHT + 1][2 * WIDTH + 1], int x_sortie,
               int y_sortie);
void remplir_matrice(int tab[WIDTH][HEIGHT]);
void afficher_matrice(int tab[WIDTH][HEIGHT]);
void afficher_arete(arete a);

#endif