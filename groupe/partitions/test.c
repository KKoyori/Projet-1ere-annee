#include <stdio.h>
#include <stdlib.h>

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

// Main avec les instructions données
int main() {
  int taille = 11;
  arbre *a = creer_arbre(taille);

  // Opérations
  fusionArbre(a, 0, 1);
  fusionArbre(a, 2, 3);
  fusionArbre(a, 10, 3);
  fusionArbre(a, 5, 9);
  fusionArbre(a, 4, 6);
  fusionArbre(a, 8, 7);
  fusionArbre(a, 9, 7);
  fusionArbre(a, 6, 8);

  exporte_dotArbre(a, taille, "partition.dot");
  system("dot -Tpng partition.dot -o partition.png");

  // Afficher le résultat final
  printf("Tableau final :\n");
  afficheArbre(a, taille);

  free(a->tab);
  free(a->hauteur);
  free(a);

  return 0;
}
