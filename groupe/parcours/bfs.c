#include <stdio.h>
#include <stdlib.h>

#define WIDTH 10  // Largeur du labyrinthe
#define HEIGHT 10 // Hauteur du labyrinthe

#define TAILLE_MAX 10
#define NB_MAX_ARETES (TAILLE_MAX * (TAILLE_MAX - 1) / 2)

typedef struct {
  int x1, y1, x2, y2; // Coordonnées des cases connectées par l'arête
  int weight;         // Poids de l'arête
} arete;

typedef struct {
  int parent;
  int hauteur;
} part;

int main() {
  srand(time(NULL));

  arete aretes[HEIGHT * WIDTH *
               2]; // PEUT AVOIR UN PROBLEME PAR RAPPORT A LA TAILLE :
                   // NORMALEMENT laby n*p -> (n-1)*p + (p-1)*n

  int nb_ar = 0;

  int matrice[WIDTH][HEIGHT];

  char laby[2 * HEIGHT + 1][2 * WIDTH + 1];

  remplir_matrice(matrice);
  // afficher_matrice(matrice); // on a bien tout = 15

  crea_laby(laby, aretes, &nb_ar, matrice);
  int nb_noeuds = WIDTH * HEIGHT;

  printf("%d\n", nb_ar);
  return 0;
}