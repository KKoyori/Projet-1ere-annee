#include <stdio.h>
#include <stdlib.h>

#define TAILLE_MAX 100

typedef struct {
  int tab[TAILLE_MAX];
  int taille;
} TasMin;

// Fonction pour retourner l'indice du parent
int parent(int i) { return (i - 1) / 2; }

// Fonction pour retourner l'indice de l'enfant gauche
int gauche(int i) { return 2 * i + 1; }

// Fonction pour retourner l'indice de l'enfant droit
int droite(int i) { return 2 * i + 2; }

// Fonction pour échanger deux éléments dans le tableau
void echanger(int *a, int *b) {
  int temp = *a;
  *a = *b;
  *b = temp;
}

// Fonction pour remonter un élément à sa place correcte
void monter(TasMin *tas, int i) {
  while (i > 0 && tas->tab[parent(i)] > tas->tab[i]) {
    echanger(&tas->tab[i], &tas->tab[parent(i)]);
    i = parent(i);
  }
}

// Fonction pour descendre un élément à sa place correcte
void descendre(TasMin *tas, int i) {
  int min = i;
  int g = gauche(i);
  int d = droite(i);

  if (g < tas->taille && tas->tab[g] < tas->tab[min]) {
    min = g;
  }
  if (d < tas->taille && tas->tab[d] < tas->tab[min]) {
    min = d;
  }
  if (min != i) {
    echanger(&tas->tab[i], &tas->tab[min]);
    descendre(tas, min);
  }
}

// Fonction pour insérer une valeur dans le tas
void inserer(TasMin *tas, int valeur) {
  if (tas->taille >= TAILLE_MAX) {
    printf("Erreur : le tas est plein.\n");
    return;
  }
  tas->tab[tas->taille] = valeur;
  monter(tas, tas->taille);
  tas->taille++;
}

// Fonction pour extraire la valeur minimale
int extraire_min(TasMin *tas) {
  if (tas->taille <= 0) {
    printf("Erreur : le tas est vide.\n");
    exit(EXIT_FAILURE);
  }
  int min_val = tas->tab[0];
  tas->tab[0] = tas->tab[tas->taille - 1];
  tas->taille--;
  descendre(tas, 0);
  return min_val;
}

// Fonction pour afficher les éléments du tas
void afficher_tas(TasMin *tas) {
  for (int i = 0; i < tas->taille; i++) {
    printf("%d ", tas->tab[i]);
  }
  printf("\n");
}

// Exemple d'utilisation
int main() {
  TasMin tas;
  tas.taille = 0;

  inserer(&tas, 10);
  inserer(&tas, 20);
  inserer(&tas, 15);
  inserer(&tas, 30);
  inserer(&tas, 5);

  printf("Tas après insertion : ");
  afficher_tas(&tas);

  printf("Min extrait : %d\n", extraire_min(&tas));

  printf("Tas après extraction : ");
  afficher_tas(&tas);

  return 0;
}