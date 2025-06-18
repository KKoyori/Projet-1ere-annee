#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure partition arborescente
typedef struct {
  int *tab;     // parent
  int *hauteur; // hauteur des racines
} arbre;

// Couleurs pour Graphviz (10 couleurs)
char *couleurs[] = {"red",    "blue", "green",   "yellow", "orange",
                    "purple", "cyan", "magenta", "brown",  "pink"};

// Génération matrice d'adjacence aléatoire (non orientée)
int **matriceAdjacenceAleatoire(int taille) {
  int **matrice = malloc(taille * sizeof(int *));
  for (int i = 0; i < taille; i++) {
    matrice[i] = malloc(taille * sizeof(int));
    for (int j = 0; j <= i; j++) {
      if (i == j) {
        matrice[i][j] = 0;
      } else {
        int a = rand() % 100;
        if (a <= 10) {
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

// Affichage matrice
void afficherMatrice(int **matrice, int taille) {
  printf("Matrice d'adjacence :\n");
  for (int i = 0; i < taille; i++) {
    for (int j = 0; j < taille; j++) {
      printf("%d ", matrice[i][j]);
    }
    printf("\n");
  }
}

// Création partition
arbre *creerPartition(int n) {
  arbre *a = malloc(sizeof(arbre));
  a->tab = malloc(n * sizeof(int));
  a->hauteur = malloc(n * sizeof(int));
  for (int i = 0; i < n; i++) {
    a->tab[i] = i;
    a->hauteur[i] = 0;
  }
  return a;
}

// Recherche racine avec compression de chemin
int trouverRacine(arbre *a, int x) {
  if (a->tab[x] != x) {
    a->tab[x] = trouverRacine(a, a->tab[x]);
  }
  return a->tab[x];
}

// Fusion par hauteur
void fusionner(arbre *a, int x, int y) {
  int rx = trouverRacine(a, x);
  int ry = trouverRacine(a, y);

  if (rx == ry)
    return;

  if (a->hauteur[rx] > a->hauteur[ry]) {
    a->tab[ry] = rx;
  } else if (a->hauteur[rx] < a->hauteur[ry]) {
    a->tab[rx] = ry;
  } else {
    a->tab[ry] = rx;
    a->hauteur[rx]++;
  }
}

// Affichage classes
void afficherClasses(arbre *a, int n) {
  printf("\nClasses des éléments :\n");
  for (int i = 0; i < n; i++) {
    printf("Élément %d -> Classe %d\n", i, trouverRacine(a, i));
  }
}

void ecrireGraphviz(const char *filename, int **matrice, int taille,
                    arbre *part) {
  FILE *f = fopen(filename, "w");
  if (!f) {
    perror("Erreur ouverture fichier");
    return;
  }

  fprintf(f, "digraph G {\n"); // Utilisation de digraph pour graphe orienté
  fprintf(f, "  node [style=filled];\n");

  // Couleur par classe
  int *racines = malloc(taille * sizeof(int));
  for (int i = 0; i < taille; i++) {
    racines[i] = trouverRacine(part, i);
  }

  int couleurIndex = 0;
  int *classeToCouleur = malloc(taille * sizeof(int));
  for (int i = 0; i < taille; i++)
    classeToCouleur[i] = -1;

  for (int i = 0; i < taille; i++) {
    int r = racines[i];
    if (classeToCouleur[r] == -1) {
      classeToCouleur[r] = couleurIndex % 10;
      couleurIndex++;
    }
  }

  // Coloration des sommets
  for (int i = 0; i < taille; i++) {
    int c = classeToCouleur[racines[i]];
    fprintf(f, "  %d [fillcolor=%s];\n", i, couleurs[c]);
  }

  // Liens de parenté (arbre orienté vers la racine)
  for (int i = 0; i < taille; i++) {
    if (part->tab[i] != i) {
      fprintf(f, "  %d -> %d;\n", i, part->tab[i]); // Flèche vers parent
    } else {
      fprintf(f, "  %d -> %d [dir=back, color=gray];\n", i,
              i); // boucle sur racine
    }
  }

  fprintf(f, "}\n");
  free(racines);
  free(classeToCouleur);
  fclose(f);
}

int main() {
  srand(time(NULL));
  int taille = 10;

  int **matrice = matriceAdjacenceAleatoire(taille);
  afficherMatrice(matrice, taille);

  arbre *part = creerPartition(taille);

  for (int i = 0; i < taille; i++) {
    for (int j = i + 1; j < taille; j++) {
      if (matrice[i][j] == 1) {
        fusionner(part, i, j);
      }
    }
  }

  afficherClasses(part, taille);

  const char *dotfile = "graph.dot";
  ecrireGraphviz(dotfile, matrice, taille, part);

  printf("\nFichier %s généré.\n", dotfile);
  printf("Génération de graph.png via dot...\n");

  char cmd[256];
  snprintf(cmd, sizeof(cmd), "dot -Tpng %s -o graph.png", dotfile);
  int ret = system(cmd);
  if (ret == 0) {
    printf("Image graph.png créée avec succès.\n");
  } else {
    printf("Erreur lors de la génération de l'image (commande dot).\n");
  }

  // Libération mémoire
  for (int i = 0; i < taille; i++) {
    free(matrice[i]);
  }
  free(matrice);

  free(part->tab);
  free(part->hauteur);
  free(part);

  /*
     0 1 2 3 4 5 6 7 8 9 10
  0 [ 1 1 0 0 0 0 0 0 0 0  0 ]
  1 [ 1 1 0 0 0 0 0 0 0 0  0 ]
  2 [ 0 0 1 1 0 0 0 0 0 0  1 ]
  3 [ 0 0 1 1 0 0 0 0 0 0  0 ]
  4 [ 0 0 0 0 1 1 1 0 0 0  0 ]
  5 [ 0 0 0 0 1 1 0 0 1 1  0 ]
  6 [ 0 0 0 0 1 0 1 0 0 0  0 ]
  7 [ 0 0 0 0 0 0 0 1 1 0  0 ]
  8 [ 0 0 0 0 0 1 0 1 1 0  0 ]
  9 [ 0 0 0 0 0 1 0 0 0 1  0 ]
  10[ 0 0 1 0 0 0 0 0 0 0  1 ]*/

  int **matrice2 = matriceAdjacenceAleatoire(11);
  // on met tout à 0
  for (int i = 0; i < 11; i++) {
    for (int j = 0; j < 11; j++) {
      matrice2[i][j] = 0;
    }
  }

  // on met les valeurs de la matrice d'adjacence donnée
  matrice2[0][1] = 1;
  matrice2[1][0] = 1;
  matrice2[2][3] = 1;
  matrice2[3][2] = 1;
  matrice2[2][10] = 1;
  matrice2[10][2] = 1;
  matrice2[4][5] = 1;
  matrice2[5][4] = 1;
  matrice2[5][6] = 1;
  matrice2[6][5] = 1;
  matrice2[6][8] = 1;
  matrice2[8][6] = 1;
  matrice2[7][8] = 1;
  matrice2[8][7] = 1;
  matrice2[7][9] = 1;
  matrice2[9][7] = 1;
  matrice2[9][5] = 1;
  matrice2[5][9] = 1;
  matrice2[6][9] = 1;
  matrice2[9][6] = 1;
  afficherMatrice(matrice2, 11);

  return 0;
}
