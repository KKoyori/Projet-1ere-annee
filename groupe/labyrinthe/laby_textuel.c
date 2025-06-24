#include "../parcours/a_star.h"
#include "../parcours/bfs.h"
#include "../parcours/dijkstra.h"
#include "../parcours/fisher-yate.h"
#include "afficher_laby.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10  // Largeur du labyrinthe
#define HEIGHT 10 // Hauteur du labyrinthe

int x_laby_sortie;
int y_laby_sortie;

//--- Joueur ---
int coord_joueur_x = (WIDTH * 2 - 1) / 2; // Au centre
int coord_joueur_y = (HEIGHT * 2 - 1) / 2;

int nbPieces = 10;

//--- Ennemi ---
int spawn_ennemi_x = 1;
int spawn_ennemi_y = 1; // Position de l'ennemi au spawn
int coord_ennemi_x;     // Position de l'ennemi actuelle
int coord_ennemi_y;

void afficher_aretes(arete *arretes, int nb_ar) {
  printf("Liste des arêtes (%d) :\n", nb_ar);
  for (int i = 0; i < nb_ar; i++) {
    printf("Arête %d : (%d, %d) <-> (%d, %d), poids = %d\n", i, arretes[i].x1,
           arretes[i].y1, arretes[i].x2, arretes[i].y2, arretes[i].weight);
  }
}

void printlabytextuel(char laby[2 * HEIGHT + 1][2 * WIDTH + 1]) {
  for (int x = 0; x < 2 * HEIGHT + 1; x++) {
    for (int y = 0; y < 2 * WIDTH + 1; y++) {
      if (laby[x][y] == '#') {
        printf("█"); // Mur
      } else if (x == coord_joueur_x && y == coord_joueur_y) {
        printf("J"); // Position du joueur
      } else if (x == coord_ennemi_x && y == coord_ennemi_y) {
        printf("E"); // Position de l'ennemi

      } else {
        printf(" "); // Passage
      }
    }
    printf("\n");
  }
}

void affichage_jeu(char laby[2 * HEIGHT + 1][2 * WIDTH + 1]) {
  system("clear"); // On nettoie le terminal

  printlabytextuel(laby);

  // Affichage des pièces
  if (nbPieces == 0) {
    printf("Vous n'avez plus de pièces.\n");
  } else {
    printf("Vous avez %d pièces.\n", nbPieces);
  }

  printf("Commandes :\n");
  printf(" z, q, s, d : Se déplacer\n");
  printf(" e : Attaquer (coûte 5 pièces)\n");
  printf(" p : Quitter le programme\n");

  printf("\n");
}

int main() {
  srand(time(NULL));

  arete aretes[HEIGHT * WIDTH * 2];
  int nb_ar = 0;
  int matrice[WIDTH][HEIGHT];
  char laby[2 * HEIGHT + 1][2 * WIDTH + 1];
  int numero_case_sortie;

  int program_on = 1;
  int estSorti = 0; // Dit si le joueur est sorti du labyrinthe

  coord_ennemi_x = spawn_ennemi_x;
  coord_ennemi_y = spawn_ennemi_y;

  printf("Position du joueur : (%d, %d)\n", coord_joueur_x, coord_joueur_y);
  remplir_matrice(matrice);
  crea_laby(laby, aretes, &nb_ar, matrice, &numero_case_sortie, 1, 0.4,
            &x_laby_sortie, &y_laby_sortie);

  printf("Coordonnées de la sortie : (%d, %d)\n", x_laby_sortie, y_laby_sortie);

  affichage_jeu(laby);

  /*
  for (int x = 0; x < 2 * HEIGHT + 1; x++) {
    for (int y = 0; y < 2 * WIDTH + 1; y++) {

      if (x == coord_joueur_x && y == coord_joueur_y) {
        printf("J"); // Position du joueur
      } else {
        printf("%c", laby[x][y]);
      }
    }
    printf("\n");
  }
    */

  while (program_on) {
    char entree = getchar();
    switch (entree) {
    case 'p': // Quitter le programme
      program_on = 0;
      break;

    case 'z': // Déplacer le joueur vers le haut
      if (coord_joueur_x - 1 == x_laby_sortie &&
          coord_joueur_y == y_laby_sortie) {
        estSorti = 1;   // Le joueur a atteint la sortie
        program_on = 0; // On quitte le programme
      } else if (coord_joueur_x > 0 &&
                 laby[coord_joueur_x - 1][coord_joueur_y] != '#') {
        coord_joueur_x -= 2;
      } else {
        printf("Déplacement impossible vers le haut.\n");
      }
      break;

    case 's': // Déplacer le joueur vers le bas
      if (coord_joueur_x + 1 == x_laby_sortie &&
          coord_joueur_y == y_laby_sortie) {
        estSorti = 1;   // Le joueur a atteint la sortie
        program_on = 0; // On quitte le programme
      } else if (coord_joueur_x < 2 * HEIGHT - 1 &&
                 laby[coord_joueur_x + 1][coord_joueur_y] != '#') {
        coord_joueur_x += 2;
      } else {
        printf("Déplacement impossible vers le bas.\n");
      }
      break;

    case 'q': // Déplacer le joueur vers la gauche
      if (coord_joueur_x == x_laby_sortie &&
          coord_joueur_y - 1 == y_laby_sortie) {
        estSorti = 1;   // Le joueur a atteint la sortie
        program_on = 0; // On quitte le programme
      } else if (coord_joueur_y > 0 &&
                 laby[coord_joueur_x][coord_joueur_y - 1] != '#') {
        coord_joueur_y -= 2;
      } else {
        printf("Déplacement impossible vers la gauche.\n");
      }
      break;

    case 'd': // Déplacer le joueur vers la droite
      if (coord_joueur_x == x_laby_sortie &&
          coord_joueur_y + 1 == y_laby_sortie) {
        estSorti = 1;   // Le joueur a atteint la sortie
        program_on = 0; // On quitte le programme
      } else if (coord_joueur_y < 2 * WIDTH - 1 &&
                 laby[coord_joueur_x][coord_joueur_y + 1] != '#') {
        coord_joueur_y += 2;
      } else {
        printf("Déplacement impossible vers la droite.\n");
      }
      break;

    case 'e': // Attaquer (coûte 5 pièces mais en redonne 2 si on tue un
              // ennemi
      if (nbPieces >= 5) {
        nbPieces -= 5;
        printf("Vous avez attaqué ! \n");
      } else {
        printf("Pas assez de pièces pour attaquer.\n");
      }
      break;

    default:
      continue;
    }

    affichage_jeu(laby);
  }

  if (estSorti) {
    printf("Vous avez trouvé la sortie !\n");
  } else {
    printf("Vous avez quitté le jeu.\n");
  }

  return 0;
}
