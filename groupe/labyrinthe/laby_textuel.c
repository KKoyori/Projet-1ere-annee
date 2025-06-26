#include "../parcours/a_star.h"
#include "../parcours/algo1.h"
#include "../parcours/algo2.h"
#include "../parcours/bfs.h"
#include "../parcours/dijkstra.h"
#include "../parcours/fisher-yate.h"
#include "afficher_laby.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PIECES 10
#define NB_LABYS_A_FINIR 5

int x_laby_sortie;
int y_laby_sortie;

int nbLabyrinthesFinis = 0;

int program_on = 1;

//--- Joueur ---
int coord_joueur_x = ((WIDTH - 1) / 2) * 2 + 1; // Au centre, coordonnée impaire
int coord_joueur_y = ((HEIGHT - 1) / 2) * 2 + 1;
int nbVies = 3;
int nbTourJoueurEtourdi = 0;
int nbPieces = 0;
int joueurEstMort = 0;
int estSorti = 0; // Dit si le joueur est sorti du labyrinthe

//--- Ennemi ---
int spawn_ennemi_x;
int spawn_ennemi_y; // Position de l'ennemi au spawn
int coord_ennemi_x; // Position de l'ennemi actuelle
int coord_ennemi_y;
int ennemiEstMort = 0;
int toursAvantRespawnEnnemi = 0;

//--- Pièces ---
int pieces_x[MAX_PIECES];
int pieces_y[MAX_PIECES];
int pieces_ramassees[MAX_PIECES]; // 0 = pas ramassée, 1 = ramassée

//--- Fantôme ---
int spawn_fantome_x = (WIDTH * 2 - 1) / 2;
int spawn_fantome_y = (HEIGHT * 2 - 1) / 2; // Position du fantôme au spawn
int coord_fantome_x;                        // Position du fantôme actuelle
int coord_fantome_y;
int fantomeAGagne = 0;

//--- Vortex ---
int coord_vortex_x = 0;
int coord_vortex_y = 0;

void afficher_aretes(arete *arretes, int nb_ar) {
  printf("Liste des arêtes (%d) :\n", nb_ar);
  for (int i = 0; i < nb_ar; i++) {
    printf("Arête %d : (%d, %d) <-> (%d, %d), poids = %d\n", i, arretes[i].x1,
           arretes[i].y1, arretes[i].x2, arretes[i].y2, arretes[i].weight);
  }
}

void printlabytextuel(char laby[2 * HEIGHT + 1][2 * WIDTH + 1]) {
  // printf("position du joueur : (%d, %d)\n", coord_joueur_x, coord_joueur_y);
  // printf("laby[%d][%d] = %c\n", coord_joueur_x, coord_joueur_y,
  //        laby[coord_joueur_x][coord_joueur_y]);
  printf("Position de la sortie : (%d, %d)\n", x_laby_sortie, y_laby_sortie);
  for (int x = 0; x < 2 * HEIGHT + 1; x++) {
    for (int y = 0; y < 2 * WIDTH + 1; y++) {
      if (x == x_laby_sortie && y == y_laby_sortie) {
        printf("\033[32m█\033[0m");
      } else if (laby[x][y] == '#') {
        printf("█"); // Mur
      } else if (x == coord_ennemi_x && y == coord_ennemi_y && !ennemiEstMort) {
        printf("\033[31m█\033[0m"); // Position de l'ennemi
      } else if (x == coord_joueur_x && y == coord_joueur_y) {
        printf("\033[34m█\033[0m"); // Position du joueur
      } else if (x == coord_fantome_x && y == coord_fantome_y) {
        printf("\033[93m█\033[0m"); // Fantôme
      } else {
        int est_piece = 0;
        for (int k = 0; k < MAX_PIECES; k++) {
          if (!pieces_ramassees[k] && x == pieces_x[k] && y == pieces_y[k]) {
            printf("◦");
            est_piece = 1;
            break;
          }
        }
        if (!est_piece) {
          if (x == coord_vortex_x && y == coord_vortex_y) {
            printf("@"); // Vortex
          } else {
            printf(" "); // Vide
          }
        }
      }
    }
    printf("\n");
  }
}

void affichage_jeu(char laby[2 * HEIGHT + 1][2 * WIDTH + 1]) {
  // system("clear"); // On nettoie le terminal QUELQUES MINI MODIFS À FAIRE SI
  //  ON VEUT FAIRE ÇA

  printlabytextuel(laby);

  printf("\n");

  if (nbTourJoueurEtourdi > 0) {
    printf("Vous êtes sonné et ne pouvez pas bouger pendant %d tour(s).\n",
           nbTourJoueurEtourdi);
  }

  // Affichage des pièces
  printf("Vie restante : %d\n", nbVies);
  if (nbPieces == 0) {
    printf("Vous n'avez pas de pièce.\n");
  } else {
    printf("Pièces : %d\n", nbPieces);
  }
  printf("Labyrinthes terminés : %d/%d\n", nbLabyrinthesFinis,
         NB_LABYS_A_FINIR);

  printf("\nCommandes :\n");
  printf(" z, q, s, d : Se déplacer\n");
  printf(" e : Attaquer (coûte 5 pièces)\n");
  printf(" p : Quitter le programme\n");

  printf("\n");

  printf("\033[34m█\033[0m : Joueur\n");
  printf("\033[31m█\033[0m : Ennemi\n");
  printf("\033[93m█\033[0m : Fantôme\n");
  printf("\033[32m█\033[0m : Sortie\n");
  printf("◦ : Pièce non ramassée\n");
  printf("@ : Vortex (téléporte aléatoirement)\n");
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

void generer_vortex(char laby[2 * HEIGHT + 1][2 * WIDTH + 1]) {
  int trouve = 0;
  while (!trouve) {
    int x = (rand() % HEIGHT) * 2 + 1;
    int y = (rand() % WIDTH) * 2 + 1;

    if (laby[x][y] != '#' && !(x == coord_joueur_x && y == coord_joueur_y)) {
      coord_vortex_x = x;
      coord_vortex_y = y;
      trouve = 1;
    }
  }
}

void deplacer_joueur(int dx, int dy, char laby[2 * HEIGHT + 1][2 * WIDTH + 1]) {
  int entre_x = coord_joueur_x + dx;
  int entre_y = coord_joueur_y + dy;
  int new_x = coord_joueur_x + dx * 2;
  int new_y = coord_joueur_y + dy * 2;

  if (nbTourJoueurEtourdi > 0) {
    printf("Vous êtes sonné et ne pouvez pas bouger pendant %d tour(s).\n",
           nbTourJoueurEtourdi);
    return;
  } else {

    // Vérifie qu’on reste dans les limites du tableau
    if (new_x < 0 || new_x >= 2 * HEIGHT + 1 || new_y < 0 ||
        new_y >= 2 * WIDTH + 1) {
      printf("Déplacement hors limites.\n");
      return;
    }

    // Vérifie que l’on ne traverse pas de mur
    if (laby[entre_x][entre_y] == '#' || laby[new_x][new_y] == '#') {
      printf("Déplacement impossible (mur).\n");
      return;
    }

    // Déplacement autorisé
    coord_joueur_x = new_x;
    coord_joueur_y = new_y;

    // Vérifie si le joueur atteint la sortie
    if (coord_joueur_x == x_laby_sortie && coord_joueur_y == y_laby_sortie) {
      estSorti = 1;
    }

    // Vortex : téléportation si on marche dessus
    if (coord_joueur_x == coord_vortex_x && coord_joueur_y == coord_vortex_y) {
      int tx, ty;
      do {
        tx = (rand() % HEIGHT) * 2 + 1;
        ty = (rand() % WIDTH) * 2 + 1;
      } while (laby[tx][ty] == '#' ||
               (tx == coord_joueur_x && ty == coord_joueur_y) ||
               (tx == coord_ennemi_x && ty == coord_ennemi_y));

      coord_joueur_x = tx;
      coord_joueur_y = ty;
      printf("Vous avez été téléporté par le vortex !\n");
      generer_vortex(laby); // Regénère le vortex à une nouvelle position
    }

    verifier_ramassage_piece();
  }
}

void spawn_ennemi_aléatoirement(char laby[2 * HEIGHT + 1][2 * WIDTH + 1]) {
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
}

int main() {
  srand(time(NULL));

  while (nbLabyrinthesFinis < NB_LABYS_A_FINIR && nbVies > 0 &&
         !joueurEstMort && !fantomeAGagne) {
    printf("Labyrinthe %d/%d\n", nbLabyrinthesFinis + 1, NB_LABYS_A_FINIR);

    arete aretes[HEIGHT * WIDTH * 2];
    int nb_ar = 0;
    int matrice[WIDTH][HEIGHT];
    char laby[2 * HEIGHT + 1][2 * WIDTH + 1];
    int numero_case_sortie;

    // printf("Position du joueur : (%d, %d)\n", coord_joueur_x,
    // coord_joueur_y);
    remplir_matrice(matrice);
    crea_laby(laby, aretes, &nb_ar, matrice, &numero_case_sortie, 1, 0.1,
              &x_laby_sortie, &y_laby_sortie);
    // printf("Position de la sortie : (%d, %d)\n", x_laby_sortie,
    // y_laby_sortie);

    generer_pieces(laby);
    generer_vortex(laby);

    // On fait spawn l'ennemi aléatoirement sur un bord du labyrinthe
    spawn_ennemi_aléatoirement(laby);

    // Spawn fantôme sur la case du joueur
    coord_fantome_x = coord_joueur_x;
    coord_fantome_y = coord_joueur_y;

    // printf("Spawn fantôme : (%d, %d)\n", coord_fantome_x, coord_fantome_y);

    // printf("Position de l'ennemi : (%d, %d) Spawn : (%d, %d) \n",
    // coord_ennemi_x, coord_ennemi_y, spawn_ennemi_x, spawn_ennemi_y);

    // printf("Coordonnées de la sortie : (%d, %d)\n", x_laby_sortie,
    // y_laby_sortie);

    // Conversion en labyrinthe 1D

    int chemin_fantome[HEIGHT * WIDTH * 2];
    int taille_chemin_fantome = 0;
    int index_chemin_fantome = 1; // commence à 1 car 0 = position actuelle

    int labyInt1D[MAX_SIZE * MAX_SIZE];
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        labyInt1D[i * WIDTH + j] = matrice[i][j];
      }
    }

    Point startF = {coord_fantome_x / 2, coord_fantome_y / 2};

    Point sortie = {x_laby_sortie, y_laby_sortie};

    algo2(labyInt1D, WIDTH, HEIGHT, startF.x, startF.y, sortie.x, sortie.y,
          chemin_fantome, &taille_chemin_fantome);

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

    // int distance[MAX_SIZE][MAX_SIZE];
    // bool visited[MAX_SIZE][MAX_SIZE];
    int chemin_noeud_ennemi[HEIGHT * WIDTH * 2];
    int taille_chemin_ennemi = 0;

    const int dx[] = {1, 0, -1, 0};
    const int dy[] = {0, 1, 0, -1};
    const int directionValues[] = {4, 2, 1, 8};

    while (program_on) {
      char entree = getchar();
      switch (entree) {
      case 'p': // Quitter le programme
        program_on = 0;
        nbVies = 0; // Pour sortir de la boucle principale
        break;

      case 'z':
        deplacer_joueur(-1, 0, laby);
        break;
      case 's':
        deplacer_joueur(1, 0, laby);
        break;
      case 'q':
        deplacer_joueur(0, -1, laby);
        break;
      case 'd':
        deplacer_joueur(0, 1, laby);
        break;

      case 'e': // Attaquer (coûte 5 pièces mais en redonne 2 si on tue
                // un ennemi
        if (nbPieces >= 5) {
          nbPieces -= 5;
          printf("Vous avez attaqué ! \n");
          if (!ennemiEstMort && ((abs(coord_joueur_x - coord_ennemi_x) == 2 &&
                                  coord_joueur_y == coord_ennemi_y) ||
                                 (abs(coord_joueur_y - coord_ennemi_y) == 2 &&
                                  coord_joueur_x == coord_ennemi_x))) {
            ennemiEstMort = 1; // Ennemi tué
            nbPieces += 2;     // Récompense
            toursAvantRespawnEnnemi = 5;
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

      if (estSorti) {
        nbLabyrinthesFinis++;
        if (nbLabyrinthesFinis >= NB_LABYS_A_FINIR) {
          printf("Bravo ! Vous avez terminé les %d labyrinthes.\n",
                 NB_LABYS_A_FINIR);
          break;
        }

        // Réinitialiser les positions du joueur, ennemi, vortex, etc.
        coord_joueur_x = ((WIDTH - 1) / 2) * 2 + 1;
        coord_joueur_y = ((HEIGHT - 1) / 2) * 2 + 1;
        ennemiEstMort = 0;
        estSorti = 0;
        program_on = 1; // Peut rester à 1 tout le long
        break; // Sort de la boucle `while (program_on)` pour relancer un
               // nouveau labyrinthe
      }

      //--- Mise à jour de l'ennemi ---
      if (!ennemiEstMort) {
        Point startE = {coord_ennemi_x / 2,
                        coord_ennemi_y / 2}; // peut être ici le pb
        Point destJoueur = {coord_joueur_x / 2, coord_joueur_y / 2};

        // printf("Appel de algo1 avec (%d,%d) vers (%d,%d)\n", startE.x,
        // startE.y, destJoueur.x, destJoueur.y);

        algo1(labyInt1D, (int *)matrice, startE, destJoueur, dx, dy,
              directionValues, chemin_noeud_ennemi, &taille_chemin_ennemi);

        /*
        printf("Taille chemin noeud : %d\n", taille_chemin_ennemi);
        for (int i = 0; i < taille_chemin_ennemi; i++) {
          printf("Noeud[%d] = %d\n", i, chemin_noeud_ennemi[i]);
        }*/

        // Déplacement vers le prochain point du chemin
        if (taille_chemin_ennemi >= 2) {
          int prochain = chemin_noeud_ennemi[1]; // [0] = position actuelle, [1]
                                                 // = prochaine
          int px = (prochain / WIDTH) * 2 + 1;
          int py = (prochain % WIDTH) * 2 + 1;

          coord_ennemi_x = px;
          coord_ennemi_y = py;
        }

        if (coord_ennemi_x == coord_joueur_x &&
            coord_ennemi_y == coord_joueur_y) {
          printf("L'ennemi vous a attrapé !\n");
          nbVies--;
          nbTourJoueurEtourdi = 3; // Tours sans déplacement
          ennemiEstMort = 1;
          spawn_ennemi_aléatoirement(laby);
          ennemiEstMort = 0;

          if (nbVies <= 0) {
            joueurEstMort = 1;
            program_on = 0;
          }
        }
      } else { // Ennemi mort
        if (toursAvantRespawnEnnemi > 0) {
          toursAvantRespawnEnnemi--;
        }
        if (toursAvantRespawnEnnemi == 0) {
          spawn_ennemi_aléatoirement(laby);
          ennemiEstMort = 0;
          printf("L'ennemi est de retour !\n");
        }
      }

      // --- Mise à jour du fantôme ---
      if (!fantomeAGagne && index_chemin_fantome < taille_chemin_fantome) {
        int prochain = chemin_fantome[index_chemin_fantome];
        int px = (prochain / WIDTH) * 2 + 1;
        int py = (prochain % WIDTH) * 2 + 1;

        coord_fantome_x = px;
        coord_fantome_y = py;
        index_chemin_fantome++;

        if (coord_fantome_x == x_laby_sortie &&
            coord_fantome_y == y_laby_sortie) {
          fantomeAGagne = 1;
          program_on = 0;
        }
      }

      // printf("Position du joueur : (%d, %d)\n", coord_joueur_x,
      // coord_joueur_y); printf("Position de l'ennemi : (%d, %d)\n",
      // coord_ennemi_x, coord_ennemi_y);

      if (nbTourJoueurEtourdi > 0) {
        nbTourJoueurEtourdi--;
      }
      affichage_jeu(laby);
    }
  }
  if (joueurEstMort) {
    printf("Vous êtes mort..\n");
  } else if (fantomeAGagne) {
    printf("Le fantôme a atteint la sortie avant vous... Vous avez perdu !\n");
  } else {
    printf("Vous avez quitté le jeu.\n");
  }

  return 0;
}