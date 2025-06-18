#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
  int *tab;
  int *hauteur;
} arbre;

int **matriceAdjacenceAleatoire(int taille) {
  int **matrice = malloc(taille * sizeof(int *));
  for (int i = 0; i < taille; i++) {
    matrice[i] = malloc(taille * sizeof(int));
    for (int j = 0; j <= i; j++) {
      if (rand() % 70 <= 10) {
        matrice[i][j] = 1;
      } else if (i == j) {
        matrice[i][j] = 1;
      } else {
        matrice[i][j] = 0;
      }
    }
  }
  return matrice;
}

void afficherMatrice(int **matrice, int taille) {
  printf("Matrice d'adjacence :\n");
  for (int i = 0; i < taille; i++) {
    for (int j = 0; j <= i; j++) {
      printf("%d ", matrice[i][j]);
    }
    printf("\n");
  }
}

// Création de l'arbre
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

// Afficher l'arbre
void afficheArbre(arbre *a, int taille) {
  for (int i = 0; i < taille; i++) {
    printf("indice: %d, valeur: %d\n", i, a->tab[i]);
  }
  printf("\n");
}

// Récupérer la classe d'un élément (trouver la racine)
int recuperer_classeArbre(arbre *a, int element) {
  if (a->tab[element] != element) {
    a->tab[element] =
        recuperer_classeArbre(a, a->tab[element]); // Compression de chemin
  }
  return a->tab[element];
}

// Fusionner deux classes
void fusionArbre(arbre *a, int x, int y) {
  int classe_x = recuperer_classeArbre(a, x);
  int classe_y = recuperer_classeArbre(a, y);

  if (classe_x != classe_y) {
    if (a->hauteur[classe_x] > a->hauteur[classe_y]) {
      a->tab[classe_y] = classe_x;
    } else if (a->hauteur[classe_x] < a->hauteur[classe_y]) {
      a->tab[classe_x] = classe_y;
    } else {
      a->tab[classe_y] = classe_x;
      a->hauteur[classe_x]++;
    }
  }
}

arbre *fusionAlea(int **matriceAdj, int taille) {
  // Fusion aléatoire des classes à partir d'une matrice d'adjacence
  arbre *a = creer_arbre(taille); // Taille de l'arbre
  for (int i = 0; i < taille; i++) {
    for (int j = 0; j <= i; j++) {
      if (matriceAdj[i][j] == 1 && i != j) {
        fusionArbre(a, i, j);
      }
    }
  }
  return a;
}

int main() {
  srand(time(NULL));
  /*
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

  lister_partition(p);
*/

  // system("dot -Tpng partition.dot -o partition.png");

  int **m = matriceAdjacenceAleatoire(10);
  afficherMatrice(m, 10);
  printf("\n");

  arbre *a = fusionAlea(m, 10);
  afficheArbre(a, 10);

  return 0;
}