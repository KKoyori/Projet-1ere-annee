#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

Partition *creerAleatoire(int taille) {
  Partition *p = malloc(sizeof(Partition));
  p->classes = malloc(taille * sizeof(int));
  p->taille = taille;
  for (int i = 0; i < taille; i++) {
    p->classes[i] = rand() % taille;
  }
  return p;
}

int **matriceAdjacence(Partition *p, int taille) {
  // Allocation de la matrice carrée taille x taille
  int **matrice = malloc(taille * sizeof(int *));
  if (matrice == NULL) {
    fprintf(stderr, "Erreur d'allocation mémoire\n");
    return NULL;
  }

  for (int i = 0; i < taille; i++) {
    matrice[i] = malloc(taille * sizeof(int));
    if (matrice[i] == NULL) {
      fprintf(stderr, "Erreur d'allocation mémoire\n");
      // Libérer ce qui a été alloué avant d'abandonner
      for (int k = 0; k < i; k++)
        free(matrice[k]);
      free(matrice);
      return NULL;
    }
  }

  // Remplissage de la matrice
  for (int i = 0; i < taille; i++) {
    for (int j = 0; j < taille; j++) {
      matrice[i][j] = (p->classes[i] == p->classes[j]) ? 1 : 0;
    }
  }

  return matrice;
}

void afficherMatrice(int **matrice, int taille) {
  // Affichage des indices de colonnes
  printf("    ");
  for (int j = 0; j < taille; j++) {
    printf("%3d ", j);
  }
  printf("\n");

  // Ligne de séparation
  printf("    ");
  for (int j = 0; j < taille; j++) {
    printf("----");
  }
  printf("\n");

  // Affichage des lignes avec indices
  for (int i = 0; i < taille; i++) {
    printf("%3d|", i); // Indice de ligne
    for (int j = 0; j < taille; j++) {
      printf("%3d ", matrice[i][j]);
    }
    printf("\n");
  }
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

void matriceToDot(int **matrice, int taille, const char *nomFichier,
                  Partition *p) {
  FILE *f = fopen(nomFichier, "w");
  if (f == NULL) {
    printf("Erreur lors de la création du fichier DOT.\n");
    return;
  }

  fprintf(f, "digraph G {\n"); // Graphe orienté

  for (int i = 0; i < taille; i++) {
    fprintf(f, "  %d;\n", i); // Crée les sommets
  }

  for (int i = 0; i < taille; i++) {
    if (p->classes[i] != i) { // Si ce n'est pas un représentant
      fprintf(f, "  %d -> %d;\n", i, p->classes[i]); // Flèche vers représentant
    }
  }

  fprintf(f, "}\n");
  fclose(f);
}

int main() {
  srand(time(NULL));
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

  Partition *a = creerAleatoire(taille);
  printf("Partition aléatoire :\n");
  afficher(a);

  int **matrice = matriceAdjacence(p, taille);
  afficherMatrice(matrice, taille);

  matriceToDot(matrice, taille, "partition.dot", p);
  printf("Matrice d'adjacence écrite dans partition.dot\n");
  system("dot -Tpng partition.dot -o partition.png");

  return 0;
}