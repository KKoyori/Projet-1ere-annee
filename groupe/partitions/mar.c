#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int *classes;
  int taille;
} Partition;

Partition *creer(int taille) {
  Partition *p = malloc(sizeof(Partition));
  p->classes = malloc(taille * sizeof(int));
  p->taille = taille;
  for (int i = 0; i < taille; i++) {
    p->classes[i] = i;
  }
  return p;
}

void afficher(Partition *p) {
  printf("Indices : ");
  for (int i = 0; i < p->taille; i++) {
    printf("%d ", i);
  }
  printf("\nClasses : ");
  for (int i = 0; i < p->taille; i++) {
    printf("%d ", p->classes[i]);
  }
  printf("\n");
}

int recuperer_classe(Partition *p, int x) {
  // renvoie l'identifiant de la classe de x
  if (x < 0 || x >= p->taille) {
    fprintf(stderr, "Erreur : index hors limites\n");
    return -1;
  } else {
    return p->classes[x];
  }
}

void fusionner(Partition *p, int x, int y) {
  if (x < 0 || x >= p->taille || y < 0 || y >= p->taille) {
    fprintf(stderr, "Erreur : index hors limites pour la fusion\n");
    return;
  }
  int classe_x = recuperer_classe(p, x);
  int classe_y = recuperer_classe(p, y);
  if (classe_x != classe_y) {
    p->classes[y] = classe_x; // Fusionner les classes

  } else {
    printf("Les indices %d et %d sont déjà dans la même classe.\n", x, y);
  }
}

int main() {
  int taille = 10; // Exemple de taille
  Partition *p = creer(taille);

  afficher(p);

  // Exemple de fusion
  int x = 2, y = 3; // Indices à fusionner
  fusionner(p, x, y);
  afficher(p);

  // Récupération de la classe d'un élément
  int classe_y = recuperer_classe(p, y);
  printf("La classe de l'élément %d est : %d\n", y, classe_y);

  // Libération de la mémoire
  free(p->classes);
  free(p);

  return 0;
}