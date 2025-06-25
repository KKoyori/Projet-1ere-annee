#include "../parcours/a_star.h"
#include "../parcours/algo1.h"
#include "../parcours/bfs.h"
#include "../parcours/dijkstra.h"
#include "../parcours/fisher-yate.h"
#include "afficher_laby.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10  // Largeur du labyrinthe
#define HEIGHT 10 // Hauteur du labyrinthe

#define MAX_PIECES 10

int x_laby_sortie;
int y_laby_sortie;

//--- Joueur ---
int coord_joueur_x = (WIDTH * 2 - 1) / 2; // Au centre
int coord_joueur_y = (HEIGHT * 2 - 1) / 2;
int nbPieces = 0;
int joueurEstMort = 0;

//--- Ennemi ---
int spawn_ennemi_x = 0;
int spawn_ennemi_y = 0; // Position de l'ennemi au spawn
int coord_ennemi_x;     // Position de l'ennemi actuelle
int coord_ennemi_y;
int ennemiEstMort = 0;

//--- Pièces ---
int pieces_x[MAX_PIECES];
int pieces_y[MAX_PIECES];
int pieces_ramassees[MAX_PIECES]; // 0 = pas ramassée, 1 = ramassée

//--- Fanttôme ---
int spawn_fantome_x = 0;
int fantome_y = 0;   // Position du fantôme au spawn
int coord_fantome_x; // Position du fantôme actuelle
int coord_fantome_y;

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
      } else if (x == coord_ennemi_x && y == coord_ennemi_y && !ennemiEstMort) {
        printf("E"); // Position de l'ennemi
      } else if (x == coord_joueur_x && y == coord_joueur_y) {
        printf("J"); // Position du joueur
      } else {
        int est_piece = 0;
        for (int k = 0; k < MAX_PIECES; k++) {
          if (!pieces_ramassees[k] && x == pieces_x[k] && y == pieces_y[k]) {
            printf(".");
            est_piece = 1;
            break;
          }
        }
        if (!est_piece)
          printf(" ");
      }
    }
    printf("\n");
  }
}

void affichage_jeu(char laby[2 * HEIGHT + 1][2 * WIDTH + 1]) {
  // system("clear"); // On nettoie le terminal

  printlabytextuel(laby);

  // Affichage des pièces
  if (nbPieces == 0) {
    printf("Vous n'avez pas de pièce.\n");
  } else {
    printf("Vous avez %d pièces.\n", nbPieces);
  }

  printf("Commandes :\n");
  printf(" z, q, s, d : Se déplacer\n");
  printf(" e : Attaquer (coûte 5 pièces)\n");
  printf(" p : Quitter le programme\n");

  printf("\n");
}

void generer_pieces(char laby[2 * HEIGHT + 1][2 * WIDTH + 1]) {
  int nb = 0;
  while (nb < MAX_PIECES) {
    int x = (rand() % HEIGHT) * 2 + 1;
    int y = (rand() % WIDTH) * 2 + 1;

    // Vérifie que ce n'est pas un mur, ni sur le joueur, ni sur l'ennemi
    if (laby[x][y] != '#' && !(x == coord_joueur_x && y == coord_joueur_y) &&
        !(x == coord_ennemi_x && y == coord_ennemi_y)) {

      int deja_pris = 0;
      for (int i = 0; i < nb; i++) {
        if (pieces_x[i] == x && pieces_y[i] == y) {
          deja_pris = 1;
          break;
        }
      }

      if (!deja_pris) {
        pieces_x[nb] = x;
        pieces_y[nb] = y;
        pieces_ramassees[nb] = 0;
        nb++;
      }
    }
  }
}

void verifier_ramassage_piece() {
  for (int i = 0; i < MAX_PIECES; i++) {
    if (!pieces_ramassees[i] && pieces_x[i] == coord_joueur_x &&
        pieces_y[i] == coord_joueur_y) {
      pieces_ramassees[i] = 1;
      nbPieces++;
      printf("Vous avez ramassé une pièce ! (+1 pièce)\n");
    }
  }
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

  printf("Position du joueur : (%d, %d)\n", coord_joueur_x, coord_joueur_y);
  remplir_matrice(matrice);
  crea_laby(laby, aretes, &nb_ar, matrice, &numero_case_sortie, 1, 0.4,
            &x_laby_sortie, &y_laby_sortie);

  generer_pieces(laby);

  int bords_possibles[4] = {0, 1, 2,
                            3}; // 0 = haut, 1 = bas, 2 = gauche, 3 = droite
  int max_attempts = 100;
  int tentative = 0;
  int spawn_trouve = 0;

  while (!spawn_trouve && tentative < max_attempts) {
    int bord = rand() % 4; // Choisit un bord au hasard

    int i, j;
    switch (bord) {
    case 0: // Haut (ligne 1)
      i = 1;
      j = (rand() % WIDTH) * 2 + 1;
      break;
    case 1: // Bas (dernière ligne utile)
      i = 2 * HEIGHT - 1;
      j = (rand() % WIDTH) * 2 + 1;
      break;
    case 2: // Gauche (colonne 1)
      i = (rand() % HEIGHT) * 2 + 1;
      j = 1;
      break;
    case 3: // Droite
      i = (rand() % HEIGHT) * 2 + 1;
      j = 2 * WIDTH - 1;
      break;
    }

    if (laby[i][j] != '#' && !(i == coord_joueur_x && j == coord_joueur_y)) {
      spawn_ennemi_x = i;
      spawn_ennemi_y = j;
      spawn_trouve = 1;
    }

    tentative++;
  }

  coord_ennemi_x = spawn_ennemi_x;
  coord_ennemi_y = spawn_ennemi_y;

  // printf("Position de l'ennemi : (%d, %d) Spawn : (%d, %d) \n",
  // coord_ennemi_x,
  // coord_ennemi_y, spawn_ennemi_x, spawn_ennemi_y);

  // printf("Coordonnées de la sortie : (%d, %d)\n", x_laby_sortie,
  // y_laby_sortie);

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

  int labyInt[MAX_SIZE][MAX_SIZE]; // Le labyrinthe version entiers pour algo1
  int distance[MAX_SIZE][MAX_SIZE];
  bool visited[MAX_SIZE][MAX_SIZE];
  int chemin_noeud[HEIGHT * WIDTH * 2];
  int taille_chemin_noeud = 0;

  for (int i = 0; i < HEIGHT; i++) { // On convertit matrice en labyInt
    for (int j = 0; j < WIDTH; j++) {
      labyInt[i][j] = matrice[i][j];
    }
  }

  printf("LabyInt :\n");
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%d ", labyInt[i][j]);
    }
    printf("\n");
  }

  const int dx[] = {1, 0, -1, 0};
  const int dy[] = {0, 1, 0, -1};
  const int directionValues[] = {4, 2, 1, 8};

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
      verifier_ramassage_piece(); // Vérifie si une pièce a été ramassée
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
      verifier_ramassage_piece();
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
      verifier_ramassage_piece();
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
      verifier_ramassage_piece();
      break;

    case 'e': // Attaquer (coûte 5 pièces mais en redonne 2 si on tue un
              // ennemi
      if (nbPieces >= 5) {
        nbPieces -= 5;
        printf("Vous avez attaqué ! \n");
        if (!ennemiEstMort && ((abs(coord_joueur_x - coord_ennemi_x) == 2 &&
                                coord_joueur_y == coord_ennemi_y) ||
                               (abs(coord_joueur_y - coord_ennemi_y) == 2 &&
                                coord_joueur_x == coord_ennemi_x))) {
          ennemiEstMort = 1; // Ennemi tué
          nbPieces += 2;     // Récompense
          printf("Vous avez tué l'ennemi et gagné 2 pièces !\n");
        } else {
          printf("Aucun ennemi à attaquer à proximité (-5 pièces).\n");
        }
      } else {
        printf("Pas assez de pièces pour attaquer.\n");
      }
      break;

    default:
      continue;
    }

    //--- Mise à jour de l'ennemi ---
    if (!ennemiEstMort) {
      Point startE = {coord_ennemi_x / 2,
                      coord_ennemi_y / 2}; // peut être ici le pb
      Point destJoueur = {coord_joueur_x / 2, coord_joueur_y / 2};

      // printf("Appel de algo1 avec (%d,%d) vers (%d,%d)\n", startE.x,
      // startE.y, destJoueur.x, destJoueur.y);

      algo1(labyInt, distance, visited, startE, destJoueur, dx, dy,
            directionValues, chemin_noeud, &taille_chemin_noeud);
      /*
      printf("Taille chemin noeud : %d\n", taille_chemin_noeud);
      for (int i = 0; i < taille_chemin_noeud; i++) {
        printf("Noeud[%d] = %d\n", i, chemin_noeud[i]);
      }*/

      // Déplacement vers le prochain point du chemin
      if (taille_chemin_noeud >= 2) {
        int prochain =
            chemin_noeud[1]; // [0] = position actuelle, [1] = prochaine
        int px = (prochain / WIDTH) * 2 + 1;
        int py = (prochain % WIDTH) * 2 + 1;

        coord_ennemi_x = px;
        coord_ennemi_y = py;
      }

      if (coord_ennemi_x == coord_joueur_x &&
          coord_ennemi_y == coord_joueur_y) {
        printf("L'ennemi vous a attrapé !\n");
        joueurEstMort = 1;
        program_on = 0;
      }
    }

    // printf("Position du joueur : (%d, %d)\n", coord_joueur_x,
    // coord_joueur_y); printf("Position de l'ennemi : (%d, %d)\n",
    // coord_ennemi_x, coord_ennemi_y);
    affichage_jeu(laby);
  }

  if (estSorti) {
    printf("Vous avez trouvé la sortie !\n");
  } else if (joueurEstMort) {
    printf("Vous êtes mort..\n");
  } else {
    printf("Vous avez quitté le jeu.\n");
  }

  return 0;
}
