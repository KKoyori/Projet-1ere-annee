#ifndef GRAPHE_H
#define GRAPHE_H

#include <stdio.h>

#define TAILLE_MAX 10


extern char *couleurs[];

void matriceAdjacenceAleatoire(int matrice[TAILLE_MAX][TAILLE_MAX], int taille);
void afficherMatrice(int matrice[TAILLE_MAX][TAILLE_MAX], int taille);
void creerPartition(int tab[], int hauteur[], int taille);
int trouverRacine(int tab[], int x);
void afficherClasses(int tab[], int taille);
void ecrireGraphviz(const char *filename, int taille, int tab[]);
void ecrireGraphvizParClasse(int nbClasses, int classes[TAILLE_MAX][TAILLE_MAX], int tailles[TAILLE_MAX], int tab[]);
void fusionner(int tab[], int hauteur[], int x, int y);
void fusionAlea(int tab[], int hauteur[], int taille);
void regrouperParClasse(int tab[], int taille, int classes[TAILLE_MAX][TAILLE_MAX], int tailles[TAILLE_MAX], int *nbClasses);

#endif 