// graphe_couple.h
#ifndef GRAPHE_COUPLE_H
#define GRAPHE_COUPLE_H

#include "fisher-yate.h"

#define TAILLE_MAX WIDTH
#define NB_MAX_ARETES (TAILLE_MAX * (TAILLE_MAX - 1) / 2)

typedef struct {
  int nb_noeuds;
  int nb_aretes;
  int tab[NB_MAX_ARETES][2];
} graphe;

void ecrireGraphviz(const char *filename, graphe *g);
void ecrireGraphvizParClasse(graphe *g, int nbClasses,
                             int classes[TAILLE_MAX][TAILLE_MAX],
                             int tailles[TAILLE_MAX]);
void fusionArretes(graphe *g, int tab[], int hauteur[]);
void creerPartition(int tab[], int hauteur[], int taille);
int trouverRacine(int tab[], int x);
void fusionner(int tab[], int hauteur[], int x, int y);
void regrouperParClasse(int tab[], int taille,
                        int classes[TAILLE_MAX][TAILLE_MAX],
                        int tailles[TAILLE_MAX], int *nbClasses);

#endif
