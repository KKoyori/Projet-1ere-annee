#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAILLE_MAX 10
#define NB_MAX_ARETES (TAILLE_MAX * (TAILLE_MAX - 1) / 2)

// Couleurs pour Graphviz
char *couleurs[] = {"red",    "blue", "green",   "yellow", "orange",
                    "purple", "cyan", "magenta", "brown",  "pink"};

typedef struct {
  int nb_noeuds;
  int nb_aretes;
  int tab[NB_MAX_ARETES][2];
} graphe; // nouvelle structure avec des aretes

void genererGrapheAleatoire(graphe *g, int taille) {
  g->nb_noeuds = taille;
  g->nb_aretes = 0;
  for (int i = 0; i < taille; i++) {
    for (int j = 0; j < i; j++) {
      if (rand() % 12 == 1 &&
          g->nb_aretes < NB_MAX_ARETES) // on va donner des aretes aléatoires
                                        // avec une proba de 1/12
      {
        g->tab[g->nb_aretes][0] = i;
        g->tab[g->nb_aretes][1] = j;
        g->nb_aretes++;
      }
    }
  }
}

void afficherGraphe(graphe *g) {
  printf("Liste des arêtes du graphe :\n");
  for (int i = 0; i < g->nb_aretes; i++) {
    printf("%d -- %d\n", g->tab[i][0], g->tab[i][1]);
  }
}

void creerPartition(int tab[], int hauteur[],
                    int taille) // meme fonction que précédement
{
  for (int i = 0; i < taille; i++) {
    tab[i] = i;
    hauteur[i] = 1;
  }
}

int trouverRacine(int tab[], int x) // meme fonction que précédement
{
  if (tab[x] != x) {
    return trouverRacine(tab, tab[x]);
  }
  return tab[x];
}

void fusionner(int tab[], int hauteur[], int x,
               int y) // meme fonction que précédement
{
  int rx = trouverRacine(tab, x);
  int ry = trouverRacine(tab, y);

  if (rx != ry) {
    if (hauteur[rx] > hauteur[ry]) {
      tab[ry] = rx;
    } else if (hauteur[rx] < hauteur[ry]) {
      tab[rx] = ry;
    } else {
      tab[rx] = ry;
      hauteur[ry]++;
    }
  }
}

void ecrireGraphviz(const char *filename,
                    graphe *g) // meme fonction que précédement (quasiment)
{
  FILE *f = fopen(filename, "w");
  if (!f) {
    perror("Erreur ouverture fichier");
    return;
  }

  fprintf(f, "graph G {\n");
  for (int i = 0; i < g->nb_noeuds; i++) {
    fprintf(f, "  %d;\n", i);
  }

  for (int i = 0; i < g->nb_aretes; i++) {
    fprintf(f, "  %d -- %d;\n", g->tab[i][0], g->tab[i][1]);
  }

  fprintf(f, "}\n");
  fclose(f);

  // Génération du PNG
  char cmd[128];
  snprintf(cmd, sizeof(cmd), "dot -Tpng %s -o graph_couple.png", filename);
  system(cmd);
}

void regrouperParClasse(int tab[], int taille,
                        int classes[TAILLE_MAX][TAILLE_MAX],
                        int tailles[TAILLE_MAX],
                        int *nbClasses) // même fonction
{
  int racineToClasse[TAILLE_MAX];
  for (int i = 0; i < TAILLE_MAX; i++)
    racineToClasse[i] = -1;

  *nbClasses = 0;

  for (int i = 0; i < taille; i++) {
    int racine = trouverRacine(tab, i);
    int classeIndex = racineToClasse[racine];

    if (classeIndex == -1) {
      classeIndex = (*nbClasses)++;
      racineToClasse[racine] = classeIndex;
      tailles[classeIndex] = 0;
    }
    classes[classeIndex][tailles[classeIndex]++] = i;
  }
}

void ecrireGraphvizParClasse(graphe *g, int nbClasses,
                             int classes[TAILLE_MAX][TAILLE_MAX],
                             int tailles[TAILLE_MAX]) {
  int classeParNoeud[TAILLE_MAX];
  for (int k = 0; k < nbClasses; k++) {
    for (int i = 0; i < tailles[k]; i++) {
      int noeud = classes[k][i];
      classeParNoeud[noeud] = k;
    }
  }

  for (int k = 0; k < nbClasses; k++) {
    char dotfile[64];
    snprintf(dotfile, sizeof(dotfile), "classe_couple_%d.dot", k);

    FILE *f = fopen(dotfile, "w");
    if (!f) {
      perror("Erreur ouverture fichier");
      continue;
    }

    fprintf(f, "graph G {\n");
    const char *couleur = couleurs[k % 10];

    // noeuds colorés pour meilleur dinstinction
    for (int i = 0; i < tailles[k]; i++) {
      int noeud = classes[k][i];
      fprintf(f, "  %d [style=filled, fillcolor=%s];\n", noeud, couleur);
    }

    for (int i = 0; i < g->nb_aretes; i++) {
      int u = g->tab[i][0];
      int v = g->tab[i][1];
      if (classeParNoeud[u] == k && classeParNoeud[v] == k) {
        fprintf(f, "  %d -- %d;\n", u, v);
      }
    }

    fprintf(f, "}\n");
    fclose(f);

    char cmd[128];
    snprintf(cmd, sizeof(cmd), "dot -Tpng %s -o classe_couple%d.png", dotfile,
             k);
    system(cmd);
  }
}

void fusionArretes(graphe *g, int tab[], int hauteur[]) // remplace fusionAlea
{
  for (int i = 0; i < g->nb_aretes; i++) {
    int u = g->tab[i][0];
    int v = g->tab[i][1];
    fusionner(tab, hauteur, u, v);
    printf("Fusion: %d <-> %d\n", u, v);
  }
}

int main() {
  srand(time(NULL));
  int taille = 10;
  int tab[TAILLE_MAX];
  int hauteur[TAILLE_MAX];
  graphe g;

  creerPartition(tab, hauteur, taille);
  genererGrapheAleatoire(&g, taille);
  afficherGraphe(&g);

  fusionArretes(&g, tab, hauteur);

  int classes[TAILLE_MAX][TAILLE_MAX];
  int tailles[TAILLE_MAX];
  int nbClasses;

  regrouperParClasse(tab, taille, classes, tailles, &nbClasses);
  printf("\n--- Classes regroupées ---\n");
  for (int k = 0; k < nbClasses; k++) {
    printf("Classe %d : ", k);
    for (int i = 0; i < tailles[k]; i++) {
      printf("%d ", classes[k][i]);
    }
    printf("\n");
  }
  ecrireGraphviz("graph_couple.dot", &g);
  ecrireGraphvizParClasse(&g, nbClasses, classes, tailles);

  return 0;
}
