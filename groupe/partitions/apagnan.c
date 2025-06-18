#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAILLE_MAX 100

// Couleurs pour Graphviz
char *couleurs[] = {"red",    "blue", "green",   "yellow", "orange",
                    "purple", "cyan", "magenta", "brown",  "pink"};

// Génération matrice d'adjacence aléatoire (non orientée)
void matriceAdjacenceAleatoire(int matrice[TAILLE_MAX][TAILLE_MAX],
                               int taille) {
  for (int i = 0; i < taille; i++) {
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
}

// Affichage matrice
void afficherMatrice(int matrice[TAILLE_MAX][TAILLE_MAX], int taille) {
  printf("Matrice d'adjacence :\n");
  for (int i = 0; i < taille; i++) {
    for (int j = 0; j < taille; j++) {
      printf("%d ", matrice[i][j]);
    }
    printf("\n");
  }
}

// Création partition
void creerPartition(int tab[], int hauteur[], int taille) {
  for (int i = 0; i < taille; i++) {
    tab[i] = i;
    hauteur[i] = 0;
  }
}

// Recherche racine avec compression de chemin
int trouverRacine(int tab[], int x) {
  if (tab[x] != x) {
    tab[x] = trouverRacine(tab, tab[x]);
  }
  return tab[x];
}

// Fusion par hauteur
void fusionner(int tab[], int hauteur[], int x, int y) {
  int rx = trouverRacine(tab, x);
  int ry = trouverRacine(tab, y);

  if (rx == ry)
    return;

  if (hauteur[rx] > hauteur[ry]) {
    tab[ry] = rx;
  } else if (hauteur[rx] < hauteur[ry]) {
    tab[rx] = ry;
  } else {
    tab[ry] = rx;
    hauteur[rx]++;
  }
}

// Affichage classes
void afficherClasses(int tab[], int taille) {
  printf("\nClasses des éléments :\n");
  for (int i = 0; i < taille; i++) {
    printf("Élément %d -> Classe %d\n", i, trouverRacine(tab, i));
  }
}

// Écriture fichier .dot pour Graphviz
void ecrireGraphviz(const char *filename, int taille, int tab[]) {
  FILE *f = fopen(filename, "w");
  if (!f) {
    perror("Erreur ouverture fichier");
    return;
  }

  fprintf(f, "digraph G {\n");
  fprintf(f, "  node [style=filled];\n");

  int racines[TAILLE_MAX];
  int classeToCouleur[TAILLE_MAX];

  for (int i = 0; i < taille; i++) {
    racines[i] = trouverRacine(tab, i);
  }

  for (int i = 0; i < taille; i++) {
    classeToCouleur[i] = -1;
  }

  int couleurIndex = 0;
  for (int i = 0; i < taille; i++) {
    int r = racines[i];
    if (classeToCouleur[r] == -1) {
      classeToCouleur[r] = couleurIndex % 10;
      couleurIndex++;
    }
  }

  for (int i = 0; i < taille; i++) {
    int c = classeToCouleur[racines[i]];
    fprintf(f, "  %d [fillcolor=%s];\n", i, couleurs[c]);
  }

  for (int i = 0; i < taille; i++) {
    if (tab[i] != i) {
      fprintf(f, "  %d -> %d;\n", i, tab[i]);
    } else {
      fprintf(f, "  %d -> %d [dir=back, color=gray];\n", i, i);
    }
  }

  fprintf(f, "}\n");
  fclose(f);
}

int main() {
  srand(time(NULL));
  int taille = 10;

  int matrice[TAILLE_MAX][TAILLE_MAX];
  int tab[TAILLE_MAX];
  int hauteur[TAILLE_MAX];

  matriceAdjacenceAleatoire(matrice, taille);
  afficherMatrice(matrice, taille);

  creerPartition(tab, hauteur, taille);

  for (int i = 0; i < taille; i++) {
    for (int j = i + 1; j < taille; j++) {
      if (matrice[i][j] == 1) {
        fusionner(tab, hauteur, i, j);
      }
    }
  }

  afficherClasses(tab, taille);

  const char *dotfile = "graph.dot";
  ecrireGraphviz(dotfile, taille, tab);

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

  return 0;
}
