#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAILLE 10

typedef struct {
  int *tab;
  int *hauteur;
} arbre;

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

int **matriceAdjacenceAleatoire(int taille) {
  int **matrice = malloc(taille * sizeof(int *));
  for (int i = 0; i < taille; i++) {
    matrice[i] = malloc(taille * sizeof(int));
    for (int j = 0; j <= i; j++) {
      if (i == j) {
        matrice[i][j] = 1;
      } else {
        int n = rand() % 100;
        if (n <= 15) {
          matrice[i][j] = 1;
          matrice[j][i] = 1;
        } else {
          matrice[i][j] = 0;
          matrice[j][i] = 0;
        }
      }
    }
  }
  return matrice;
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
      a->tab[classe_x] = classe_y;
      a->hauteur[classe_y]++;
    }
  }
}

void exporte_dotArbre(arbre *a, int taille, const char *nom_fichier) {
  FILE *f = fopen(nom_fichier, "w");
  if (!f) {
    perror("Erreur d'ouverture du fichier");
    return;
  }

  fprintf(f, "digraph Partition {\n");

  for (int i = 0; i < taille; i++) {
    fprintf(f, "  %d;\n", i); // pour déclarer tous les nœuds
    if (a->tab[i] != i) {
      fprintf(f, "  %d -> %d;\n", i, a->tab[i]);
    }
  }

  fprintf(f, "}\n");
  fclose(f);

  printf("Fichier DOT exporté dans : %s\n", nom_fichier);
}

void fusionAlea(arbre *a, int **matriceAdj, int taille) {
  // Fusion aléatoire des classes à partir d'une matrice d'adjacence
  // arbre *a = creer_arbre(taille); // Taille de l'arbre
  /*int matriceAdj[10][10] = {
      {1, 0, 0, 0, 0, 0, 0, 0, 1, 1}, {0, 1, 0, 0, 1, 0, 0, 0, 0, 0},
      {0, 0, 1, 0, 1, 0, 0, 0, 0, 0}, {0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
      {0, 1, 1, 0, 1, 0, 0, 0, 1, 0}, {0, 0, 0, 0, 0, 1, 1, 0, 0, 0},
      {0, 0, 0, 0, 0, 1, 1, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
      {1, 0, 0, 0, 1, 0, 0, 0, 1, 0}, {1, 0, 0, 0, 0, 0, 0, 0, 0, 1}};*/
  for (int i = 0; i < taille; i++) {
    for (int j = 0; j < taille; j++) {
      if (matriceAdj[i][j] == 1) {
        fusionArbre(a, i, j);
      }
    }
  }
}

void afficherMatrice(int **matrice, int taille) {
  printf("Matrice d'adjacence :\n");
  for (int i = 0; i < taille; i++) {
    for (int j = 0; j < taille; j++) {
      printf("%d ", matrice[i][j]);
    }
    printf("\n");
  }
}

void dfs(int node, int representant, int tableau[], int matrice[TAILLE][TAILLE],
         bool visite[]) {
  visite[node] = true;
  tableau[node] = representant;

  for (int i = 0; i < TAILLE; i++) {
    if (matrice[node][i] == 1 && !visite[i]) {
      dfs(i, representant, tableau, matrice, visite);
    }
  }
}

// Main avec les instructions données
int main() {
  srand(time(NULL));
  /*int taille = 11;
  arbre *a = creer_arbre(taille);

  // Opérations
  fusionArbre(a, 0, 1);
  fusionArbre(a, 2, 3);
  fusionArbre(a, 10, 3);
  fusionArbre(a, 5, 9);
  fusionArbre(a, 4, 6);
  fusionArbre(a, 8, 7);
  fusionArbre(a, 9, 7);
  fusionArbre(a, 6, 8);*/

  int taille = 10;

  arbre *a = creer_arbre(taille);

  fusionArbre(a, 0, 0);
  fusionArbre(a, 1, 1);
  fusionArbre(a, 1, 5);
  fusionArbre(a, 1, 8);
  fusionArbre(a, 2, 2);
  fusionArbre(a, 2, 3);
  fusionArbre(a, 2, 7);
  fusionArbre(a, 3, 3);
  fusionArbre(a, 3, 4);
  fusionArbre(a, 3, 5);
  fusionArbre(a, 3, 6);
  fusionArbre(a, 3, 8);
  fusionArbre(a, 4, 4);
  fusionArbre(a, 5, 1);
  fusionArbre(a, 5, 3);
  fusionArbre(a, 5, 5);
  fusionArbre(a, 6, 3);
  fusionArbre(a, 6, 6);
  fusionArbre(a, 6, 7);
  fusionArbre(a, 6, 9);
  fusionArbre(a, 7, 2);
  fusionArbre(a, 7, 6);
  fusionArbre(a, 7, 7);
  fusionArbre(a, 8, 1);
  fusionArbre(a, 8, 3);
  fusionArbre(a, 8, 8);
  fusionArbre(a, 8, 9);
  fusionArbre(a, 9, 6);
  fusionArbre(a, 9, 8);
  fusionArbre(a, 9, 9);

  printf("Tableau final :\n");
  afficheArbre(a, taille);

  int **m = matriceAdjacenceAleatoire(10);
  afficherMatrice(m, 10);
  printf("\n");

  arbre *b = creer_arbre(taille);
  fusionAlea(b, m, 10);

  printf("Tableau final :\n");
  afficheArbre(b, taille);

  exporte_dotArbre(a, taille, "test.dot");
  system("dot -Tpng test.dot -o test.png");

  // Afficher le résultat final

  free(a->tab);
  free(a->hauteur);
  free(a);

  int matrice[TAILLE][TAILLE] = {
      {1, 1, 1, 0, 0, 0, 0, 0, 0, 1}, {1, 1, 0, 0, 0, 0, 1, 0, 1, 0},
      {1, 0, 1, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 1, 1, 0, 0, 0, 0, 0},
      {0, 0, 0, 1, 1, 1, 0, 0, 0, 0}, {0, 0, 0, 0, 1, 1, 0, 0, 0, 0},
      {0, 1, 0, 0, 0, 0, 1, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
      {0, 1, 0, 0, 0, 0, 0, 0, 1, 0}, {1, 0, 0, 0, 0, 0, 0, 0, 0, 1}};

  int tableau[TAILLE];       // [indice][valeur]
  bool visite[TAILLE] = {0}; // Indique si un nœud a été visité

  // Identifier les composantes connexes et leur représentant
  for (int i = 0; i < TAILLE; i++) {
    if (!visite[i]) {
      dfs(i, i, tableau, matrice, visite); // Chaque composante est représentée
                                           // par le premier nœud visité
    }
  }

  // Affichage du tableau
  printf("Tableau [indice][valeur] :\n");
  for (int i = 0; i < TAILLE; i++) {
    printf("indice: %d, valeur: %d\n", i, tableau[i]);
  }

  return 0;
}
