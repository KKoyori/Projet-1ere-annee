#include "../parcours/a_star.h"
#include "../parcours/bfs.h"
#include "../parcours/fisher-yate.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10  // Largeur du labyrinthe
#define HEIGHT 10 // Hauteur du labyrinthe
#define TILE_SIZE 96

#define FRAME_WIDTH 32
#define FRAME_HEIGHT 32
#define FRAME_COUNT 4
#define ANIMATION_SPEED 100 // Millisecondes par frame

void afficher_aretes(arete *arretes, int nb_ar) {
  printf("Liste des arêtes (%d) :\n", nb_ar);
  for (int i = 0; i < nb_ar; i++) {
    printf("Arête %d : (%d, %d) <-> (%d, %d), poids = %d\n", i, arretes[i].x1,
           arretes[i].y1, arretes[i].x2, arretes[i].y2, arretes[i].weight);
  }
}

SDL_Texture *charger_textures(SDL_Renderer *renderer, const char *filename) {
  SDL_Surface *surface = IMG_Load(filename);
  if (!surface) {
    printf("Erreur chargement %s: %s\n", filename, IMG_GetError());
    exit(1);
  }
  SDL_Texture *tileset = SDL_CreateTextureFromSurface(renderer, surface);
  SDL_FreeSurface(surface);
  return tileset;
}

void afficher_labyrinthe(SDL_Renderer *renderer, SDL_Texture *tileset,
                         int matrice[WIDTH][HEIGHT]) {
  SDL_Rect dest = {0, 0, TILE_SIZE, TILE_SIZE};
  SDL_Rect src = {0, 0, 32, 32};

  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      int val = matrice[y][x]; // Valeur dans la matrice (entre 0 et 15)
      int col;
      int row;

      int compteurCoins = 0; // Compteur pour savoir quel coin afficher
      // 0 - Pas de coin (même système que pour les murs mais pour les coins)
      // 1 - Coin haut gauche
      // 2 - Coin haut droit
      // 4 - Coin bas droit
      // 8 - Coin bas gauche
      // Les sommes sont plusieurs coins en même temps

      int valVoisinHaut = (y > 0) ? matrice[y - 1][x] : 0;
      int valVoisinDroite = (x < WIDTH - 1) ? matrice[y][x + 1] : 0;
      int valVoisinBas = (y < HEIGHT - 1) ? matrice[y + 1][x] : 0;
      int valVoisinGauche = (x > 0) ? matrice[y][x - 1] : 0;

      switch (val) {
      case 0: // Pas de mur
        // Coin haut gauche
        if (valVoisinHaut == 8 || valVoisinHaut == 9 || valVoisinHaut == 10 ||
            valVoisinHaut == 11 || valVoisinGauche == 1 ||
            valVoisinGauche == 9 || valVoisinGauche == 5 ||
            valVoisinGauche == 13) {
          compteurCoins += 1;
        }

        // Coin haut droit
        if (valVoisinHaut == 2 || valVoisinHaut == 3 || valVoisinHaut == 10 ||
            valVoisinHaut == 11 || valVoisinDroite == 1 ||
            valVoisinDroite == 3 || valVoisinDroite == 5 ||
            valVoisinDroite == 7) {
          compteurCoins += 2;
        }

        // Coin bas droit
        if (valVoisinDroite == 4 || valVoisinDroite == 6 ||
            valVoisinDroite == 5 || valVoisinDroite == 7 || valVoisinBas == 2 ||
            valVoisinBas == 6 || valVoisinBas == 10 || valVoisinBas == 14) {
          compteurCoins += 4;
        }

        // Coin bas gauche
        if (valVoisinBas == 8 || valVoisinBas == 12 || valVoisinBas == 10 ||
            valVoisinBas == 14 || valVoisinGauche == 4 ||
            valVoisinGauche == 12 || valVoisinGauche == 5 ||
            valVoisinGauche == 13) {
          compteurCoins += 8;
        }

        // Maintenant on prend le bon sprite
        switch (compteurCoins) {
        case 0: // Pas de coin
          col = 2;
          row = 3;
          break;
        case 1: // Coin haut gaucheCoin haut gauche, droit, bas droit et bas
                // gauche
          col = 5;
          row = 1;
          break;
        case 2: // Coin haut droit
          col = 4;
          row = 1;
          break;
        case 3: // Coin haut gauche et droit
          col = 7;
          row = 2;
          break;
        case 4: // Coin bas droit
          col = 4;
          row = 0;
          break;
        case 5: // Coin haut gauche et bas droit
          col = 4;
          row = 4;
          break;
        case 6: // Coin haut droit et bas droit
          col = 4;
          row = 3;
          break;
        case 7: // Coin haut gauche, droit et bas droit
          col = 5;
          row = 5;
          break;
        case 8: // Coin bas gauche
          col = 5;
          row = 0;
          break;
        case 9: // Coin haut gauche et bas gauche
          col = 5;
          row = 4;
          break;
        case 10: // Coin haut droit et bas gauche
          col = 3;
          row = 4;
          break;
        case 11: // Coin haut gauche, droit et bas gauche
          col = 6;
          row = 5;
          break;
        case 12: // Coin bas droit et bas gauche
          col = 6;
          row = 2;
          break;
        case 13: // Coin haut gauche, bas droit et bas gauche
          col = 4;
          row = 5;
          break;
        case 14: // Coin haut droit, bas droit et bas gauche
          col = 3;
          row = 5;
          break;
        case 15: // Tous les coins
          col = 3;
          row = 3;
          break;
        }
        break;

      case 1: // Mur en haut
        // 2 cas à tester : coins bas gauche et bas droit
        // Coin bas droit
        if (valVoisinDroite == 4 || valVoisinDroite == 6 ||
            valVoisinDroite == 5 || valVoisinDroite == 7 || valVoisinBas == 2 ||
            valVoisinBas == 6 || valVoisinBas == 10 || valVoisinBas == 14) {
          compteurCoins += 4;
        }

        // Coin bas gauche
        if (valVoisinBas == 8 || valVoisinBas == 12 || valVoisinBas == 10 ||
            valVoisinBas == 14 || valVoisinGauche == 4 ||
            valVoisinGauche == 12 || valVoisinGauche == 5 ||
            valVoisinGauche == 13) {
          compteurCoins += 8;
        }

        switch (compteurCoins) {
        case 0: // Pas de coin
          col = 2;
          row = 5;
          break;
        case 4: // Coin bas droit
          col = 6;
          row = 4;
          break;
        case 8: // Coin bas gauche
          col = 5;
          row = 4;
          break;
        case 12: // Coin bas droit et bas gauche
          col = 7;
          row = 1;
          break;
        }
        break;

      case 2: // Mur à droite
        // 2 cas à tester : coins haut gauche et bas gauche
        // Coin haut gauche
        if (valVoisinHaut == 8 || valVoisinHaut == 9 || valVoisinHaut == 10 ||
            valVoisinHaut == 11 || valVoisinGauche == 1 ||
            valVoisinGauche == 9 || valVoisinGauche == 5 ||
            valVoisinGauche == 13) {
          compteurCoins += 1;
        }

        // Coin bas gauche
        if (valVoisinBas == 8 || valVoisinBas == 12 || valVoisinBas == 10 ||
            valVoisinBas == 14 || valVoisinGauche == 4 ||
            valVoisinGauche == 12 || valVoisinGauche == 5 ||
            valVoisinGauche == 13) {
          compteurCoins += 8;
        }

        switch (compteurCoins) {
        case 0:
          col = 1;
          row = 3;
          break;
        case 1: // Coin haut gauche
          col = 0;
          row = 4;
          break;
        case 8: // Coin bas gauche
          col = 2;
          row = 4;
          break;
        case 9: // Coin haut gauche et bas gauche
          col = 6;
          row = 1;
          break;
        }
        break;

      case 3: // Mur en haut et à droite
        // 1 cas à tester : coin bas gauche

        // Coin bas gauche
        if (valVoisinBas == 8 || valVoisinBas == 12 || valVoisinBas == 10 ||
            valVoisinBas == 14 || valVoisinGauche == 4 ||
            valVoisinGauche == 12 || valVoisinGauche == 5 ||
            valVoisinGauche == 13) {
          compteurCoins += 8;
        }

        switch (compteurCoins) {
        case 0: // Pas de coin
          col = 3;
          row = 0;
          break;
        case 8: // Coin bas gauche
          col = 1;
          row = 0;
          break;
        }
        break;

      case 4: // Mur en bas
        // 2 cas à tester : coins haut gauche et haut droit
        // Coin haut gauche
        if (valVoisinHaut == 8 || valVoisinHaut == 9 || valVoisinHaut == 10 ||
            valVoisinHaut == 11 || valVoisinGauche == 1 ||
            valVoisinGauche == 9 || valVoisinGauche == 5 ||
            valVoisinGauche == 13) {
          compteurCoins += 1;
        }
        // Coin haut droit
        if (valVoisinHaut == 2 || valVoisinHaut == 3 || valVoisinHaut == 10 ||
            valVoisinHaut == 11 || valVoisinDroite == 1 ||
            valVoisinDroite == 3 || valVoisinDroite == 5 ||
            valVoisinDroite == 7) {
          compteurCoins += 2;
        }

        switch (compteurCoins) {
        case 0: // Pas de coin
          col = 1;
          row = 5;
          break;
        case 1: // Coin haut gauche
          col = 0;
          row = 5;
          break;
        case 2: // Coin haut droit
          col = 7;
          row = 4;
          break;
        case 3: // Coin haut gauche et droit
          col = 6;
          row = 0;
          break;
        }
        break;

      case 5: // Mur en haut et en bas
        // pas de cas à tester
        col = 7;
        row = 0;
        break;

      case 6: // Mur en bas et à droite
        // 1 cas à tester : coin haut gauche
        // Coin haut gauche
        if (valVoisinHaut == 8 || valVoisinHaut == 9 || valVoisinHaut == 10 ||
            valVoisinHaut == 11 || valVoisinGauche == 1 ||
            valVoisinGauche == 9 || valVoisinGauche == 5 ||
            valVoisinGauche == 13) {
          compteurCoins += 1;
        }

        switch (compteurCoins) {
        case 0:
          col = 3;
          row = 1;
          break;
        case 1: // Coin haut gauche
          col = 1;
          row = 1;
          break;
        }
        break;

      case 7: // Mur en haut, en bas et à droite
        // pas de cas à tester
        col = 2;
        row = 2;
        break;

      case 8: // Mur à gauche
        // 2 cas à tester : coins haut droit et bas droit
        // Coin haut droit
        if (valVoisinHaut == 2 || valVoisinHaut == 3 || valVoisinHaut == 10 ||
            valVoisinHaut == 11 || valVoisinDroite == 1 ||
            valVoisinDroite == 3 || valVoisinDroite == 5 ||
            valVoisinDroite == 7) {
          compteurCoins += 2;
        }

        // Coin bas droit
        if (valVoisinDroite == 4 || valVoisinDroite == 6 ||
            valVoisinDroite == 5 || valVoisinDroite == 7 || valVoisinBas == 2 ||
            valVoisinBas == 6 || valVoisinBas == 10 || valVoisinBas == 14) {
          compteurCoins += 4;
        }

        switch (compteurCoins) {
        case 0: // Pas de coin
          col = 0;
          row = 3;
          break;
        case 2: // Coin haut droit
          col = 7;
          row = 3;
          break;
        case 4: // Coin bas droit
          col = 1;
          row = 4;
          break;
        case 6: // Coin haut droit et bas droit
          col = 1;
          row = 2;
          break;
        }
        break;

      case 9: // Mur en haut et à gauche
        // 1 cas à tester : coin bas droit
        // Coin bas droit
        if (valVoisinDroite == 4 || valVoisinDroite == 6 ||
            valVoisinDroite == 5 || valVoisinDroite == 7 || valVoisinBas == 2 ||
            valVoisinBas == 6 || valVoisinBas == 10 || valVoisinBas == 14) {
          compteurCoins += 4;
        }

        switch (compteurCoins) {
        case 0: // Pas de coin
          col = 2;
          row = 0;
          break;
        case 4: // Coin bas droit
          col = 0;
          row = 0;
          break;
        }
        break;

      case 10: // Mur à gauche et à droite
        // pas de cas à tester
        col = 0;
        row = 2;
        break;

      case 11: // Mur en haut, à gauche et à droite
        // pas de cas à tester
        col = 5;
        row = 2;
        break;

      case 12: // Mur en bas et à gauche
        // 1 cas à tester : coin haut droit
        // Coin haut droit
        if (valVoisinHaut == 2 || valVoisinHaut == 3 || valVoisinHaut == 10 ||
            valVoisinHaut == 11 || valVoisinDroite == 1 ||
            valVoisinDroite == 3 || valVoisinDroite == 5 ||
            valVoisinDroite == 7) {
          compteurCoins += 2;
        }

        switch (compteurCoins) {
        case 0: // Pas de coin
          col = 2;
          row = 1;
          break;
        case 2: // Coin haut droit
          col = 0;
          row = 1;
          break;
        }
        break;

      case 13: // Mur en haut, en bas et à gauche
        // pas de cas à tester
        col = 3;
        row = 2;
        break;

      case 14: // Mur en bas, à gauche et à droite
        // pas de cas à tester
        col = 4;
        row = 2;
        break;

      case 15: // Mur partout
        // pas de cas à tester
        col = 6;
        row = 3;
        break;
      default:
        col = 7;
        row = 5;
        break;
      }

      src.x = col * 32;
      src.y = row * 32;

      dest.x = x * TILE_SIZE;
      dest.y = y * TILE_SIZE;

      SDL_RenderCopy(renderer, tileset, &src, &dest);
    }
  }
}

SDL_Color get_gradient_color(int value, int max) {
  SDL_Color color;
  if (max == 0) {
    color.r = 0;
    color.g = 255;
    color.b = 0; // Full green
  } else {
    float ratio = (float)value / max;
    color.r = (Uint8)(255 * ratio);       // Va de 0 à 255
    color.g = (Uint8)(255 * (1 - ratio)); // Va de 255 à 0
    color.b = 0;
  }
  color.a = 255;
  return color;
}

void afficher_distances(SDL_Renderer *renderer, TTF_Font *font, int *distances,
                        int distance_max) {
  SDL_Rect dest;
  char buffer[8];

  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      int d = distances[y * WIDTH + x];
      snprintf(buffer, sizeof(buffer), "%d", d);

      SDL_Color color = get_gradient_color(d, distance_max);
      SDL_Surface *textSurface = TTF_RenderText_Blended(font, buffer, color);
      if (!textSurface)
        continue;

      SDL_Texture *textTexture =
          SDL_CreateTextureFromSurface(renderer, textSurface);
      dest.w = textSurface->w;
      dest.h = textSurface->h;
      dest.x = x * TILE_SIZE + (TILE_SIZE - dest.w) / 2;
      dest.y = y * TILE_SIZE + (TILE_SIZE - dest.h) / 2;

      SDL_RenderCopy(renderer, textTexture, NULL, &dest);
      SDL_FreeSurface(textSurface);
      SDL_DestroyTexture(textTexture);
    }
  }
}

void dessiner_ligne_large(SDL_Renderer *renderer, int x1, int y1, int x2,
                          int y2,
                          int largeur) { // Pour faire des lignes larges
  for (int i = -largeur / 2; i <= largeur / 2; i++) {
    if (abs(y2 - y1) > abs(x2 - x1)) {
      // Ligne verticale
      SDL_RenderDrawLine(renderer, x1 + i, y1, x2 + i, y2);
    } else {
      // Ligne horizontale
      SDL_RenderDrawLine(renderer, x1, y1 + i, x2, y2 + i);
    }
  }
}

void afficher_chemin(SDL_Renderer *renderer, int *chemin, int taille_chemin) {
  SDL_SetRenderDrawColor(renderer, 255, 0, 0,
                         255); // Rouge (on peut changer si jms)

  for (int i = 0; i < taille_chemin - 1; i++) {
    int node1 = chemin[i];
    int node2 = chemin[i + 1];

    int x1 = (node1 % WIDTH) * TILE_SIZE + TILE_SIZE / 2;
    int y1 = (node1 / WIDTH) * TILE_SIZE + TILE_SIZE / 2;
    int x2 = (node2 % WIDTH) * TILE_SIZE + TILE_SIZE / 2;
    int y2 = (node2 / WIDTH) * TILE_SIZE + TILE_SIZE / 2;

    dessiner_ligne_large(renderer, x1, y1, x2, y2, 6);
  }
}

void afficher_joueur(SDL_Renderer *renderer, int noeud_joueur) {
  int x = (noeud_joueur % WIDTH) * TILE_SIZE;
  int y = (noeud_joueur / WIDTH) * TILE_SIZE;

  SDL_Rect joueur_rect = {x + TILE_SIZE / 4, y + TILE_SIZE / 4, TILE_SIZE / 2,
                          TILE_SIZE / 2};

  SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // Rouge opaque
  SDL_RenderFillRect(renderer, &joueur_rect);
}

void afficher_joueur_anime(SDL_Renderer *renderer, SDL_Texture *joueur_texture,
                           int noeud_joueur, int current_frame) {
  int x = (noeud_joueur % WIDTH) * TILE_SIZE;
  int y = (noeud_joueur / WIDTH) * TILE_SIZE - 7;

  SDL_Rect src = {current_frame * FRAME_WIDTH, 0, FRAME_WIDTH, FRAME_HEIGHT};

  SDL_Rect dest = {x, y, TILE_SIZE, TILE_SIZE};

  SDL_RenderCopy(renderer, joueur_texture, &src, &dest);
}

int main() {
  srand(time(NULL));

  arete aretes[HEIGHT * WIDTH * 2];
  int nb_ar = 0;
  int matrice[WIDTH][HEIGHT];
  char laby[2 * HEIGHT + 1][2 * WIDTH + 1];
  int numero_case_sortie;
  int affichage_distances = 0;
  int affichage_chemin = 0;
  int mode;

  int noeud_joueur = (HEIGHT / 2) * WIDTH + (WIDTH / 2) - 1;
  ; // Position du joueur (au milieu du labyrinthe)
  remplir_matrice(matrice);
  crea_laby(laby, aretes, &nb_ar, matrice, &numero_case_sortie, 1, 0.2);

  printf("%d\n", nb_ar);
  // afficher_matrice(matrice);
  printf("Labyrinthe :\n");
  printlaby(laby);

  SDL_Init(SDL_INIT_VIDEO);
  IMG_Init(IMG_INIT_PNG);
  TTF_Init();

  TTF_Font *font = TTF_OpenFont("KRUNCH.ttf", 16);
  if (!font) {
    printf("Erreur chargement police : %s\n", TTF_GetError());
    exit(1);
  }

  SDL_Window *window = SDL_CreateWindow(
      "Labyrinthe", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
      WIDTH * TILE_SIZE, HEIGHT * TILE_SIZE, 0);
  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  SDL_Texture *tileset = charger_textures(renderer, "Tileset.png");

  SDL_Texture *joueur_texture =
      IMG_LoadTexture(renderer, "sprite_perso/sprites/knight.png");
  if (!joueur_texture) {
    printf("Erreur chargement sprite joueur : %s\n", IMG_GetError());
    exit(1);
  }

  SDL_Event e;
  int quit = 0;

  //--- Distances à partir de la sortie ---
  int *distances = bfs_from_laby(aretes, nb_ar, numero_case_sortie);
  int distance_max = 0; // pour pouvoir faire le dégradé
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    if (distances[i] > distance_max)
      distance_max = distances[i];
  }
  if (affichage_distances) {
    // Distance des cases à partir de la sortie
    printf("Distances à partir de la sortie :\n");
    for (int i = 0; i < WIDTH; i++) {
      for (int j = 0; j < HEIGHT; j++) {
        printf("%2d ", distances[i * WIDTH + j]);
      }
      printf("\n");
    }
  }

  //--- Chemin du joueur vers la sortie ---
  int taille_chemin = 0;

  printf("Noeud joueur : %d\n", noeud_joueur);
  printf("Noeud sortie : %d\n", numero_case_sortie);

  int aretes_int[nb_ar][2];
  for (int i = 0; i < nb_ar; i++) {
    aretes_int[i][0] = aretes[i].x1 * WIDTH + aretes[i].y1;
    aretes_int[i][1] = aretes[i].x2 * WIDTH + aretes[i].y2;
  }

  int *chemin = chemin_vers_sortie(distances, noeud_joueur, aretes_int, nb_ar,
                                   &taille_chemin);

  int chemin_a_etoile[NMAX];
  int index_chemin_star =
      a_star(aretes, nb_ar, noeud_joueur, numero_case_sortie, manhattan,
             chemin_a_etoile);

  for (int i = 0; i < index_chemin_star; i++) {
    printf("%d\n", chemin_a_etoile[i]);
  }

  afficher_aretes(aretes, nb_ar);

  if (affichage_chemin) {
    printf("Chemin du joueur vers la sortie :\n");
    for (int i = 0; i < taille_chemin; i++) {

      printf("%d ", chemin[i]);
    }
    printf("\n");
  }

  while (!quit) {
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT ||
          (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE))
        quit = 1;
      if (e.type == SDL_KEYDOWN) {
        if (e.key.keysym.sym ==
            SDLK_d) { // Touche 'd' pour afficher les distances
          affichage_distances = !affichage_distances;
        }
        if (e.key.keysym.sym == SDLK_c) { // Touche 'c' pour afficher le chemin
          affichage_chemin = !affichage_chemin;
          printf("Chemin du joueur vers la sortie :\n");
          mode = 1;
          for (int i = 0; i < taille_chemin; i++) {

            printf("%d ", chemin[i]);
          }
          printf("\n");
        }
        if (e.key.keysym.sym == SDLK_a) {
          affichage_chemin = !affichage_chemin;
          printf("Chemin du joueur vers la sortie :\n");
          mode = 2;
          for (int i = 0; i < index_chemin_star; i++) {
            printf("%d ", chemin_a_etoile[i]);
          }
          printf("\n");
        }
      }
    }
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);
    afficher_labyrinthe(renderer, tileset, matrice);
    if (affichage_distances) {
      afficher_distances(renderer, font, distances, distance_max);
    }

    if (affichage_chemin) {
      if (mode == 1) {
        afficher_chemin(renderer, chemin, taille_chemin);
      }
      if (mode == 2) {
        afficher_chemin(renderer, chemin_a_etoile, index_chemin_star);
      }
    }

    afficher_joueur(renderer, noeud_joueur);

    SDL_RenderPresent(renderer);
  }

  SDL_DestroyTexture(tileset);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  IMG_Quit();
  SDL_Quit();
  TTF_Quit();

  return 0;
}
