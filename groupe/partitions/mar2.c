#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int *parents;  // parents[i] = parent de i (ou i si racine)
  int *hauteurs; // hauteurs[i] = hauteur de l'arbre si i est racine
  int taille;
} Partition;

// Création initiale : chaque élément est racine de son arbre
Partition *creer(int taille) {
  Partition *p = malloc(sizeof(Partition));
  p->parents = malloc(taille * sizeof(int));
  p->hauteurs = malloc(taille * sizeof(int));
  p->taille = taille;
  for (int i = 0; i < taille; i++) {
    p->parents[i] = i;
    p->hauteurs[i] = 0;
  }
  return p;
}

// Recherche de la racine avec compression de chemin (optionnelle ici)
int recuperer_classe(Partition *p, int x) {
  if (x < 0 || x >= p->taille) {
    fprintf(stderr, "Erreur : index %d hors limites\n", x);
    return -1;
  }

  if (p->parents[x] != x) {
    // Compression de chemin : optionnel mais recommandé
    p->parents[x] = recuperer_classe(p, p->parents[x]);
  }
  return p->parents[x];
}

// Fusion en tenant compte des hauteurs
void fusionner(Partition *p, int x, int y) {
  int racine_x = recuperer_classe(p, x);
  int racine_y = recuperer_classe(p, y);

  if (racine_x == racine_y) {
    printf("Les éléments %d et %d sont déjà dans la même classe.\n", x, y);
    return;
  }

  // Fusion par hauteur
  if (p->hauteurs[racine_x] > p->hauteurs[racine_y]) {
    p->parents[racine_y] = racine_x;
  } else if (p->hauteurs[racine_x] < p->hauteurs[racine_y]) {
    p->parents[racine_x] = racine_y;
  } else {
    p->parents[racine_y] = racine_x;
    p->hauteurs[racine_x]++;
  }
}

// Affichage simple
void afficher(Partition *p) {
  printf("Indices : ");
  for (int i = 0; i < p->taille; i++)
    printf("%d ", i);
  printf("\nParents : ");
  for (int i = 0; i < p->taille; i++)
    printf("%d ", p->parents[i]);
  printf("\nHauteur : ");
  for (int i = 0; i < p->taille; i++)
    printf("%d ", p->hauteurs[i]);
  printf("\n");
}

// Affiche tous les éléments de la classe de x
void lister_classe(Partition *p, int x) {
  int racine = recuperer_classe(p, x);
  printf("Éléments de la classe %d (racine %d) : ", x, racine);
  for (int i = 0; i < p->taille; i++) {
    if (recuperer_classe(p, i) == racine)
      printf("%d ", i);
  }
  printf("\n");
}

// Liste toutes les classes
void lister_partition(Partition *p) {
  int *déjà_vu = calloc(p->taille, sizeof(int));
  for (int i = 0; i < p->taille; i++) {
    int r = recuperer_classe(p, i);
    if (!déjà_vu[r]) {
      printf("Classe de %d (racine %d) : ", i, r);
      lister_classe(p, r);
      déjà_vu[r] = 1;
    }
  }
  free(déjà_vu);
}

// Libération mémoire
void liberer(Partition *p) {
  free(p->parents);
  free(p->hauteurs);
  free(p);
}

int main() {
  Partition *p = creer(11);

  fusionner(p, 0, 1);
  fusionner(p, 3, 2);
  fusionner(p, 5, 6);
  fusionner(p, 6, 7);
  fusionner(p, 6, 8);
  fusionner(p, 3, 10);
  fusionner(p, 5, 4);
  fusionner(p, 7, 9);

  afficher(p);
  lister_partition(p);

  liberer(p);
  return 0;
}
