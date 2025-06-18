#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int *tab;
  int *hauteur;
} arbre;

arbre *creer_arbre(int taille) {
  arbre *a = malloc(sizeof(arbre));
  a->tab = malloc(taille * sizeof(int));
  a->hauteur = malloc(taille * sizeof(int));
  for (int i = 0; i < taille; i++) {
    a->tab[i] = i;
    a->hauteur[i] = 1;
  }
  return a;
}

void affiche(arbre *a, int taille) {
  for (int i = 0; i < taille; i++) {
    printf("père du noeud    (%d) : (%d) \n", i, a->tab[i]);
    printf("hauteur du noeud (%d) = %d \n", i, a->hauteur[i]);
  }
}

void fusionner() {}

void free_tabs(arbre *a, int taille) {
  // faire ici
}

int main() {
  int taille = 10;

  int **m = matriceAdjacenceAleatoire(10);
  afficherMatrice(m, 10);
  printf("\n");

  arbre *a = fusionAlea(m, 10);
  afficheArbre(a, 10);

  /*int index = 5; // Exemple d'index à récupérer
  int classe = recuperer_classe(p, index);
  if (classe != -1) {
    printf("La classe de l'index %d est : %d\n", index, classe);
  }

  // Libération de la mémoire
  free(p->classes);*/
  free(a);

  return 0;
}