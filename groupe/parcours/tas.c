#include <stdio.h>
#include <stdlib.h>

#define TAILLE_MAX 100

typedef struct {
  int tableau[TAILLE_MAX];
  int taille;
} TasBinaire;

// Fonction pour retourner l'indice du parent
int parent(int i) { return (i - 1) / 2; }

// Fonction pour retourner l'indice de l'enfant gauche
int gauche(int i) { return 2 * i + 1; }

// Fonction pour retourner l'indice de l'enfant droit
int droite(int i) { return 2 * i + 2; }

int main() { return 0; }