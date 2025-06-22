#ifndef TAS_H
#define TAS_H

#define TAS_TAILLE_MAX 100

typedef struct {
  int tab[TAS_TAILLE_MAX];
  int taille;
} TasMin;

int parent_tas(int i);
int gauche_tas(int i);
int droite_tas(int i);
void echanger(int *a, int *b);
void monter(TasMin *tas, int i);
void descendre(TasMin *tas, int i);
void inserer(TasMin *tas, int valeur);
int extraire_min(TasMin *tas);
void afficher_tas(TasMin *tas);

#endif
