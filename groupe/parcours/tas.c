#include "tas.h"
#include <stdio.h>
#include <stdlib.h>

int parent_tas(int i) { return (i - 1) / 2; }
int gauche_tas(int i) { return 2 * i + 1; }
int droite_tas(int i) { return 2 * i + 2; }

void echanger(ElementTas *a, ElementTas *b) {
  ElementTas temp = *a;
  *a = *b;
  *b = temp;
}

void monter(TasMin *tas, int i) {
  while (i > 0 && tas->tab[parent_tas(i)].distance > tas->tab[i].distance) {
    echanger(&tas->tab[i], &tas->tab[parent_tas(i)]);
    i = parent_tas(i);
  }
}

void descendre(TasMin *tas, int i) {
  int min = i;
  int g = gauche_tas(i);
  int d = droite_tas(i);

  if (g < tas->taille && tas->tab[g].distance < tas->tab[min].distance)
    min = g;
  if (d < tas->taille && tas->tab[d].distance < tas->tab[min].distance)
    min = d;

  if (min != i) {
    echanger(&tas->tab[i], &tas->tab[min]);
    descendre(tas, min);
  }
}

void inserer(TasMin *tas, ElementTas elem) {
  if (tas->taille >= TAS_TAILLE_MAX) {
    printf("Erreur : le tas est plein.\n");
    return;
  }
  tas->tab[tas->taille] = elem;
  monter(tas, tas->taille);
  tas->taille++;
}

ElementTas extraire_min(TasMin *tas) {
  if (tas->taille <= 0) {
    printf("Erreur : le tas est vide.\n");
    exit(EXIT_FAILURE);
  }
  ElementTas min_val = tas->tab[0];
  tas->tab[0] = tas->tab[tas->taille - 1];
  tas->taille--;
  descendre(tas, 0);
  return min_val;
}

int est_dans(TasMin *tas, int sommet) {
  for (int i = 0; i < tas->taille; i++) {
    if (tas->tab[i].sommet == sommet) {
      return 1;
    }
  }
  return 0;
}

void mettre_a_jour(TasMin *tas, int sommet, int nouvelle_distance) {
  for (int i = 0; i < tas->taille; i++) {
    if (tas->tab[i].sommet == sommet) {
      if (nouvelle_distance < tas->tab[i].distance) {
        tas->tab[i].distance = nouvelle_distance;
        monter(tas, i);
      }
      break;
    }
  }
}

void afficher_tas(TasMin *tas) {
  for (int i = 0; i < tas->taille; i++) {
    printf("(%d, %d) ", tas->tab[i].sommet, tas->tab[i].distance);
  }
  printf("\n");
}
