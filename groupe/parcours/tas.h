#ifndef TAS_H
#define TAS_H

#include "fisher-yate.h"

#define TAS_TAILLE_MAX WIDTH *HEIGHT

typedef struct {
  int sommet;
  int distance;
} eltTas;

typedef struct {
  eltTas tab[TAS_TAILLE_MAX];
  int taille;
} TasMin;

int parent_tas(int i);
int gauche_tas(int i);
int droite_tas(int i);
void echanger(eltTas *a, eltTas *b);
void monter(TasMin *tas, int i);
void descendre(TasMin *tas, int i);
void mettre_a_jour(TasMin *tas, int sommet, int nouvelle_distance);
void inserer(TasMin *tas, eltTas valeur);
eltTas extraire_min(TasMin *tas);
void afficher_tas(TasMin *tas);
int est_dans(TasMin *tas, int sommet);

#endif
