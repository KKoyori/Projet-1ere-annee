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
    // Fusion : on remplace tous les éléments de classe_y par classe_x
    for (int i = 0; i < p->taille; i++) {
      if (p->classes[i] == classe_y) {
        p->classes[i] = classe_x;
      }
    }
  } else {
    printf("Les indices %d et %d sont déjà dans la même classe.\n", x, y);
  }
}

void lister_classe(Partition *p, int etiquette) {
  // prend en entrée une étiquette de classe, et renvoie les éléments de cette
  // classe
  printf("Éléments de la classe %d : ", etiquette);
  for (int i = 0; i < p->taille; i++) {
    if (p->classes[i] == etiquette) {
      printf("%d ", i);
    }
  }
  printf("\n");
}

void lister_partition(Partition *p) {
  // renvoie la liste des classes.
  printf("Liste des classes dans la partition :\n");
  for (int i = 0; i < p->taille; i++) {
    if (p->classes[i] ==
        i) { // Affiche seulement les représentants de chaque classe
      printf("Classe %d : ", i);
      lister_classe(p, i);
    }
  }
}

int main() {
  int taille = 11;
  Partition *p = creer(taille);

  fusionner(p, 0, 1);
  fusionner(p, 3, 2);
  fusionner(p, 5, 6);
  fusionner(p, 6, 7);
  fusionner(p, 6, 8);
  fusionner(p, 3, 10);
  fusionner(p, 5, 4);
  fusionner(p, 7, 9);
  afficher(p);
  return 0;
}