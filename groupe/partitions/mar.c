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
    p->classes[i] = i; // Initialisation des classes
  }
  return p;
}

void afficher(Partition *p) {
  printf("Indices : ");
  for (int i = 0; i < p->taille; i++) {
    printf("%d ", p->classes[i]);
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
    return -1; // Indique une erreur
  } else {
    return p->classes[x];
  }
}

int main() {
  int taille = 10; // Exemple de taille
  Partition *p = creer(taille);

  afficher(p);

  int index = 5; // Exemple d'index à récupérer
  int classe = recuperer_classe(p, index);
  if (classe != -1) {
    printf("La classe de l'index %d est : %d\n", index, classe);
  }

  // Libération de la mémoire
  free(p->classes);
  free(p);

  return 0;
}