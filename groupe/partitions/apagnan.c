#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAILLE_MAX 10

// Couleurs pour Graphviz
char *couleurs[] = {"red", "blue", "green", "yellow", "orange",
                    "purple", "cyan", "magenta", "brown", "pink"};

// Génération matrice d'adjacence aléatoire (non orientée)
void matriceAdjacenceAleatoire(int matrice[TAILLE_MAX][TAILLE_MAX],
                               int taille)
{
  for (int i = 0; i < taille; i++)
  {
    for (int j = 0; j <= i; j++)
    {
      if (i == j)
      {
        matrice[i][j] = 0;
      }
      else
      {
        int a = rand() % 10;
        if (a == 1)
        {
          matrice[i][j] = 1;
        }
        else
        {
          matrice[i][j] = 0;
        }
      }
    }
  }
}

// Affichage matrice
void afficherMatrice(int matrice[TAILLE_MAX][TAILLE_MAX], int taille)
{
  printf("Matrice d'adjacence :\n");
  for (int i = 0; i < taille; i++)
  {
    for (int j = 0; j < i; j++)
    {
      printf("%d ", matrice[i][j]);
    }
    printf("\n");
  }
}

// Création partition
void creerPartition(int tab[], int hauteur[], int taille)
{
  for (int i = 0; i < taille; i++)
  {
    tab[i] = i;
    hauteur[i] = 1;
  }
}

// Recherche racine avec compression de chemin
int trouverRacine(int tab[], int x)
{
  if (tab[x] != x)
  {
    return trouverRacine(tab, tab[x]);
  }
  return tab[x];
}

// Affichage classes
void afficherClasses(int tab[], int taille)
{
  printf("\nClasses des elements :\n");
  for (int i = 0; i < taille; i++)
  {
    // printf("Élément %d -> Classe %d\n", i, trouverRacine(tab, i));
    printf("indice : %d, valeur : %d\n", i, tab[i]);
  }
}

// Écriture fichier .dot pour Graphviz
void ecrireGraphviz(const char *filename, int taille, int tab[])
{
  FILE *f = fopen(filename, "w");
  if (!f)
  {
    perror("Erreur ouverture fichier");
    return;
  }

  fprintf(f, "graph G {\n");

  for (int i = 0; i < taille; i++)
  {
    fprintf(f, "  %d;\n", i);
  }

  for (int i = 0; i < taille; i++)
  {
    if (tab[i] != i)
    {
      fprintf(f, "  %d -- %d;\n", i, tab[i]); // non orienté
    }
    else
    {
      fprintf(f, "  %d;\n", i);
    }
  }

  fprintf(f, "}\n");
  fclose(f);
}

// Écrit un fichier Graphviz pour chaque classe, avec les arcs père-fils (tab[])
void ecrireGraphvizParClasse(int nbClasses, int classes[TAILLE_MAX][TAILLE_MAX], int tailles[TAILLE_MAX], int tab[])
{
  for (int k = 0; k < nbClasses; k++)
  {
    char dotfile[64];
    snprintf(dotfile, sizeof(dotfile), "classe_%d.dot", k);

    FILE *f = fopen(dotfile, "w");
    if (!f)
    {
      perror("Erreur ouverture fichier");
      continue;
    }

    fprintf(f, "graph G {\n");

    const char *couleur = couleurs[k % 10];

    // Affichage des nœuds
    for (int i = 0; i < tailles[k]; i++)
    {
      int noeud = classes[k][i];
      fprintf(f, "  %d [style=filled, fillcolor=%s];\n", noeud, couleur);

    }

    // Arêtes entre les nœuds de cette classe
    for (int i = 0; i < tailles[k]; i++)
    {
      int u = classes[k][i];
      int parent = tab[u];
      printf("%d p = %d\n",u,parent);
      // On ajoute une arête si le noeud n’est pas sa propre racine
      if (parent != u)
      {
        fprintf(f, "  %d -- %d;\n", u, parent);
        printf("%d\n",u);
      }
    }

    fprintf(f, "}\n");
    fclose(f);
    printf("Fichier %s généré.\n", dotfile);

    // Génération du PNG
    char cmd[128];
    snprintf(cmd, sizeof(cmd), "dot -Tpng %s -o classe_%d.png", dotfile, k);
    int ret = system(cmd);
    if (ret == 0)
    {
      printf("Image classe_%d.png créée avec succès.\n", k);
    }
    else
    {
      printf("Erreur génération classe_%d.png\n", k);
    }
  }
}


// Fusion par hauteur
void fusionner(int tab[], int hauteur[], int x, int y)
{
  int rx = trouverRacine(tab, x);
  int ry = trouverRacine(tab, y);

  if (rx != ry)
  {
    if (hauteur[rx] > hauteur[ry])
    {
      tab[ry] = rx;
      printf("%d = %d\n", tab[ry], rx);
    }
    else if (hauteur[rx] < hauteur[ry])
    {
      tab[rx] = ry;
      printf("%d = %d\n", tab[rx], ry);
    }
    else
    {
      tab[rx] = ry;
      printf("%d = %d\n", tab[rx], ry);
      hauteur[ry] = hauteur[ry] + 1;
    }
  }
}

void fusionAlea(int tab[], int hauteur[], int taille)
{
  // Fusion aléatoire des classes à partir d'une matrice d'adjacence
  // arbre *a = creer_arbre(taille); // Taille de l'arbre
  int matriceAdj[TAILLE_MAX][TAILLE_MAX] = {{1, 0, 0, 0, 0, 0, 0, 0, 1, 1}, {0, 1, 0, 0, 1, 0, 0, 0, 0, 0}, {0, 0, 1, 0, 1, 0, 0, 0, 0, 0}, {0, 0, 0, 1, 0, 0, 0, 0, 0, 0}, {0, 1, 1, 0, 1, 0, 0, 0, 1, 0}, {0, 0, 0, 0, 0, 1, 1, 0, 0, 0}, {0, 0, 0, 0, 0, 1, 1, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 1, 0, 0}, {1, 0, 0, 0, 1, 0, 0, 0, 1, 0}, {1, 0, 0, 0, 0, 0, 0, 0, 0, 1}};
  for (int i = 0; i < taille; i++)
  {
    for (int j = 0; j < i; j++)
    {
      if (matriceAdj[j][i] == 1)
      {
        fusionner(tab, hauteur, i, j);
        printf("Fusion: %d <-> %d\n", i, j);
      }
    }
  }
}

// Regroupe les indices ayant le même représentant (racine)
// Retourne un tableau de classes, et met à jour nbClasses
void regrouperParClasse(int tab[], int taille, int classes[TAILLE_MAX][TAILLE_MAX], int tailles[TAILLE_MAX], int *nbClasses)
{
  int racineToClasse[TAILLE_MAX];
  for (int i = 0; i < TAILLE_MAX; i++)
    racineToClasse[i] = -1;

  *nbClasses = 0;

  for (int i = 0; i < taille; i++)
  {
    int racine = trouverRacine(tab, i);

    int classeIndex = racineToClasse[racine];

    if (classeIndex == -1)
    {
      // Nouvelle classe
      classeIndex = (*nbClasses)++;
      racineToClasse[racine] = classeIndex;
      tailles[classeIndex] = 0;
    }

    classes[classeIndex][tailles[classeIndex]++] = i;
  }
}

int main()
{
  srand(time(NULL));
  int taille = 10;

  int matrice[TAILLE_MAX][TAILLE_MAX];
  int tab[TAILLE_MAX];
  int hauteur[TAILLE_MAX];

  // matriceAdjacenceAleatoire(matrice, taille);
  // afficherMatrice(matrice, taille);

  creerPartition(tab, hauteur, taille);
  fusionAlea(tab, hauteur, taille);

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
  if (ret == 0)
  {
    printf("Image graph.png créée avec succès.\n");
  }
  else
  {
    printf("Erreur lors de la génération de l'image (commande dot).\n");
  }

  int classes[TAILLE_MAX][TAILLE_MAX];

  for (int i = 0; i < TAILLE_MAX; i++)
  {
    for (int j = 0; j < TAILLE_MAX; j++)
    {
      classes[i][j] = -1;
    }
  }
  int tailles[TAILLE_MAX];
  int nbClasses;


  regrouperParClasse(tab, taille, classes, tailles, &nbClasses);

  

  printf("\nClasses regroupees :\n");
  for (int i = 0; i < nbClasses; i++)
  {
    printf("Classe %d : ", i);
    for (int j = 0; j < tailles[i]; j++)
    {
      if(classes[i][j] != -1){
        printf("%d ", classes[i][j]);
      }
    }
    printf("\n");
  }
  
  ecrireGraphvizParClasse(nbClasses, classes, tailles, tab);

  return 0;
}
