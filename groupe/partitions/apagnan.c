#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAILLE_MAX 10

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
        int a = rand() % 10;
        if (a == 1) {
          matrice[i][j] = 1;
        } else {
          matrice[i][j] = 0;
        }
      }
    }
  }
}

// Affichage matrice
void afficherMatrice(int matrice[TAILLE_MAX][TAILLE_MAX], int taille) {
  printf("Matrice d'adjacence :\n");
  for (int i = 0; i < taille; i++) {
    for (int j = 0; j < i; j++) {
      printf("%d ", matrice[i][j]);
    }
    printf("\n");
  }
}

// Création partition
void creerPartition(int tab[], int hauteur[], int taille) {
  for (int i = 0; i < taille; i++) {
    tab[i] = i;
    hauteur[i] = 1;
  }
}

// Recherche racine avec compression de chemin
int trouverRacine(int tab[], int x) {
  if (tab[x] != x) {
    tab[x] = trouverRacine(tab, tab[x]);
  }
  return tab[x];
}



// Affichage classes
void afficherClasses(int tab[], int taille) {
  printf("\nClasses des elements :\n");
  for (int i = 0; i < taille; i++) {
    //printf("Élément %d -> Classe %d\n", i, trouverRacine(tab, i));
    printf("indice : %d, valeur : %d\n",i,tab[i]);
  }
}

// Écriture fichier .dot pour Graphviz
void ecrireGraphviz(const char *filename, int taille, int tab[]) {
  FILE *f = fopen(filename, "w");
  if (!f) {
    perror("Erreur ouverture fichier");
    return;
  }

  fprintf(f, "graph G {\n");  // Remplacer "digraph" par "graph" pour un graphe non orienté

  for (int i = 0; i < taille; i++) {
    fprintf(f, "  %d;\n", i);
  }

  for (int i = 0; i < taille; i++) {
    if (tab[i] != i) {
      fprintf(f, "  %d -- %d;\n", i, tab[i]);  // Utiliser -- au lieu de ->
    } else {
      fprintf(f, "  %d;\n", i);  // Pas besoin de boucle vers soi, ou sinon optionnel
    }
  }

  fprintf(f, "}\n");
  fclose(f);
}


// Fusion par hauteur
void fusionner(int tab[], int hauteur[], int x, int y) {
  int rx = trouverRacine(tab, x);
  int ry = trouverRacine(tab, y);

  if (rx != ry){
      if (hauteur[rx] > hauteur[ry]) {
        tab[ry] = rx;
        printf("%d = %d\n",tab[ry],rx);
      } else if (hauteur[rx] < hauteur[ry]) {
        tab[rx] = ry;
        printf("%d = %d\n",tab[rx],ry);
      } else {
        tab[rx] = ry;
        printf("%d = %d\n",tab[rx],ry);
        hauteur[ry] = hauteur[ry]+1;
      }
  }
}



void fusionAlea(int tab[],int hauteur[], int taille) {
  // Fusion aléatoire des classes à partir d'une matrice d'adjacence
  // arbre *a = creer_arbre(taille); // Taille de l'arbre
  int matriceAdj[10][10] = {{1, 0, 0, 0, 0, 0, 0, 0, 1, 1}, {0, 1, 0, 0, 1, 0, 0, 0, 0, 0},
      {0, 0, 1, 0, 1, 0, 0, 0, 0, 0}, {0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
      {0, 1, 1, 0, 1, 0, 0, 0, 1, 0}, {0, 0, 0, 0, 0, 1, 1, 0, 0, 0},
      {0, 0, 0, 0, 0, 1, 1, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
      {1, 0, 0, 0, 1, 0, 0, 0, 1, 0}, {1, 0, 0, 0, 0, 0, 0, 0, 0, 1}};
  for (int i = 0; i < taille; i++) {
    for (int j = 0; j < i; j++) {
      if (matriceAdj[j][i] == 1) {
        fusionner(tab, hauteur,i,j);
        printf("Fusion: %d <-> %d\n", i, j);
      }
    }
  }
}

int main() {
  srand(time(NULL));
  int taille = 10;

  int matrice[TAILLE_MAX][TAILLE_MAX];
  int tab[TAILLE_MAX];
  int hauteur[TAILLE_MAX];

  //matriceAdjacenceAleatoire(matrice, taille);
  //afficherMatrice(matrice, taille);

  creerPartition(tab, hauteur, taille);
  fusionAlea(tab,hauteur,taille);

/*
  for (int i = 0; i < taille; i++) {
    for (int j = i + 1; j < taille; j++) {
      if (matrice[i][j] == 1) {
        fusionner(tab, hauteur, i, j);
      }
    }
  }
*/

    printf("test\n");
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
