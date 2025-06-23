#include "../parcours/a_star.h"
#include "../parcours/bfs.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10  // Largeur du labyrinthe
#define HEIGHT 10 // Hauteur du labyrinthe
#define TILE_SIZE 32

#define haut 1
#define droite 2
#define bas 4
#define gauche 8

void initialiser_partition(part partitions[], int size) {
  for (int i = 0; i < size; i++) {
    partitions[i].parent = i;
    partitions[i].hauteur = 1;
  }
}

int trouver_racine(part partitions[], int i) {
  if (partitions[i].parent != i) {
    return trouver_racine(partitions, partitions[i].parent);
  }
  return partitions[i].parent;
}

void fusion(part partitions[], int x, int y) {
  int rX = trouver_racine(partitions, x);
  int rY = trouver_racine(partitions, y);

  if (rX == rY)
    return;

  if (partitions[rX].hauteur < partitions[rY].hauteur) {
    partitions[rX].parent = rY;
  } else if (partitions[rX].hauteur > partitions[rY].hauteur) {
    partitions[rY].parent = rX;
  } else {
    partitions[rY].parent = rX;
    partitions[rX].hauteur++;
  }
}

// Mélange aléatoire des arêtes avec fisher-yate
void fisheryate(arete aretes[], int n) {
  for (int i = n - 1; i > 0; i--) {
    int j = rand() % (i + 1);
    arete temp = aretes[i];
    aretes[i] = aretes[j];
    aretes[j] = temp;
  }
}

void afficher_aretes(arete *arretes, int nb_ar) {
  printf("Liste des arêtes (%d) :\n", nb_ar);
  for (int i = 0; i < nb_ar; i++) {
    printf("Arête %d : (%d, %d) <-> (%d, %d), poids = %d\n", i, arretes[i].x1,
           arretes[i].y1, arretes[i].x2, arretes[i].y2, arretes[i].weight);
  }
}

int comp_ar(arete a) {
  int x1 = a.x1;
  int y1 = a.y1;
  int x2 = a.x2;
  int y2 = a.y2;
  if (x1 == x2) {
    if (y1 > y2) {
      return 1;
    } else {
      return 0;
    }
  } else {
    if (x1 > x2) {
      return 3;
    } else {
      return 2;
    }
  }
}

void crea_laby(char laby[2 * HEIGHT + 1][2 * WIDTH + 1],
               arete aretes[HEIGHT * WIDTH * 2], int *nb_ar,
               int matrice[WIDTH][HEIGHT], int *numero_case_sortie,
               int avec_alpha, float p) {

  int nb_arete = 0;

  // Initialisation des arêtes entre cases adjacentes
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x < WIDTH - 1) { // Arête horizontale
        aretes[nb_arete++] = (arete){x, y, x + 1, y, rand() % 5};
      }
      if (y < HEIGHT - 1) { // Arête verticale
        aretes[nb_arete++] = (arete){x, y, x, y + 1, rand() % 5};
      }
    }
  }

  // Mélanger aléatoirement les arêtes au lieu de trier
  fisheryate(aretes, nb_arete);

  part partitions[WIDTH * HEIGHT];
  initialiser_partition(partitions, WIDTH * HEIGHT);

  // Initialiser le labyrinthe avec des murs partout
  for (int y = 0; y < 2 * HEIGHT + 1; y++) {
    for (int x = 0; x < 2 * WIDTH + 1; x++) {
      laby[y][x] = (y % 2 == 0 || x % 2 == 0) ? '#' : ' ';
    }
  }

  // printlaby(laby);
  // afficher_matrice(matrice);

  int i = 0;

  if (avec_alpha == 0) {
    // Construire l'arbre couvrant (labyrinthe sans cycles) : Kruskal
    while (i != nb_arete) {
      arete e = aretes[i];
      int case1 = e.x1 * WIDTH + e.y1;
      int case2 = e.x2 * WIDTH + e.y2;
      // afficher_arete(e);

      if (trouver_racine(partitions, case1) !=
          trouver_racine(partitions, case2)) { // si pas de la même classe
        fusion(partitions, case1, case2);
        i++;

        int test = comp_ar(e);
        switch (test) {
        case 0:
          matrice[e.x1][e.y1] = matrice[e.x1][e.y1] - 2;
          matrice[e.x2][e.y2] = matrice[e.x2][e.y2] - 8;
          break;
        case 1:
          matrice[e.x1][e.y1] = matrice[e.x1][e.y1] - 8;
          matrice[e.x2][e.y2] = matrice[e.x2][e.y2] - 2;
          break;
        case 2:
          matrice[e.x1][e.y1] = matrice[e.x1][e.y1] - 4;
          matrice[e.x2][e.y2] = matrice[e.x2][e.y2] - 1;
          break;
        case 3:
          matrice[e.x1][e.y1] = matrice[e.x1][e.y1] - 1;
          matrice[e.x2][e.y2] = matrice[e.x2][e.y2] - 4;
          break;
        }

        // Supprimer le mur entre les deux cellules
        if (e.y1 != e.y2) { // Mur horizontal à enlever
          laby[2 * e.x1 + 1][2 * e.y1 + 2] = ' ';
        } else { // Mur vertical à enlever
          laby[2 * e.x1 + 2][2 * e.y1 + 1] = ' ';
        }
      } else {
        aretes[i] = aretes[nb_arete - 1];
        nb_arete--;
      }
      // printlaby(laby);
      // afficher_matrice(matrice);
    }
  } else {
    while (i != nb_arete) {
      arete e = aretes[i];
      int case1 = e.x1 * WIDTH + e.y1;
      int case2 = e.x2 * WIDTH + e.y2;
      float alpha = (float)rand() / RAND_MAX;

      if (trouver_racine(partitions, case1) !=
              trouver_racine(partitions, case2) ||
          alpha < p) { // si pas de la même classe
        fusion(partitions, case1, case2);
        i++;

        int test = comp_ar(e);
        switch (test) {
        case 0:
          matrice[e.x1][e.y1] = matrice[e.x1][e.y1] - 2;
          matrice[e.x2][e.y2] = matrice[e.x2][e.y2] - 8;
          break;
        case 1:
          matrice[e.x1][e.y1] = matrice[e.x1][e.y1] - 8;
          matrice[e.x2][e.y2] = matrice[e.x2][e.y2] - 2;
          break;
        case 2:
          matrice[e.x1][e.y1] = matrice[e.x1][e.y1] - 4;
          matrice[e.x2][e.y2] = matrice[e.x2][e.y2] - 1;
          break;
        case 3:
          matrice[e.x1][e.y1] = matrice[e.x1][e.y1] - 1;
          matrice[e.x2][e.y2] = matrice[e.x2][e.y2] - 4;
          break;
        }

        // Supprimer le mur entre les deux cellules
        if (e.y1 != e.y2) { // Mur horizontal à enlever
          laby[2 * e.x1 + 1][2 * e.y1 + 2] = ' ';
        } else { // Mur vertical à enlever
          laby[2 * e.x1 + 2][2 * e.y1 + 1] = ' ';
        }
      } else {
        aretes[i] = aretes[nb_arete - 1];
        nb_arete--;
      }
      // printlaby(laby);
      // afficher_matrice(matrice);
    }
  }

  *nb_ar = nb_arete;

  int x_sortie;
  int y_sortie;
  int rdm;
  int pos_arete = rand() % 4; // 0: haut, 1: bas, 2: gauche, 3: droite
  switch (pos_arete) {
  case 0: // Sortie en haut
    rdm = 2 * (rand() % WIDTH) + 1;
    laby[0][rdm] = ' ';
    x_sortie = 0;
    y_sortie = rdm;
    break;
  case 1: // Sortie en bas
    rdm = 2 * (rand() % WIDTH) + 1;
    laby[2 * HEIGHT][rdm] = ' ';
    x_sortie = 2 * HEIGHT;
    y_sortie = rdm;
    break;
  case 2: // Sortie à gauche
    rdm = 2 * (rand() % HEIGHT) + 1;
    laby[rdm][0] = ' ';
    x_sortie = rdm;
    y_sortie = 0;
    break;
  case 3: // Sortie à droite
    rdm = 2 * (rand() % HEIGHT) + 1;
    laby[rdm][2 * WIDTH] = ' ';
    x_sortie = rdm;
    y_sortie = 2 * WIDTH;
    break;
  }
  printf("Coordonnées sortie laby : (%d %d)\n", x_sortie, y_sortie);
  if (x_sortie == 0) {
    y_sortie = (y_sortie / 2);
    matrice[x_sortie][y_sortie] = matrice[x_sortie][y_sortie] - 1;
  } else if (x_sortie == 2 * HEIGHT) {
    x_sortie = HEIGHT - 1;
    y_sortie = (y_sortie / 2);
    matrice[x_sortie][y_sortie] = matrice[x_sortie][y_sortie] - 4;
  } else if (y_sortie == 0) {
    x_sortie = (x_sortie / 2);
    matrice[x_sortie][y_sortie] = matrice[x_sortie][y_sortie] - 8;
  } else {
    y_sortie = WIDTH - 1;
    x_sortie = (x_sortie / 2);
    matrice[x_sortie][y_sortie] = matrice[x_sortie][y_sortie] - 2;
  }
  printf("Coordonnées sortie matrice : (%d %d)\n", x_sortie, y_sortie);
  *numero_case_sortie = x_sortie * WIDTH + y_sortie;
}

void printlaby(char laby[2 * HEIGHT + 1][2 * WIDTH + 1]) {
  for (int x = 0; x < 2 * HEIGHT + 1; x++) {
    for (int y = 0; y < 2 * WIDTH + 1; y++) {
      if (laby[x][y] == '#') {
        printf("█"); // Mur
                     // printf("x");
      } else {
        printf(" "); // Passage
      }
    }
    printf("\n");
  }
}

void remplir_matrice(int tab[WIDTH][HEIGHT]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      tab[i][j] = 15;
    }
  }
}

void afficher_matrice(int tab[WIDTH][HEIGHT]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%2d ", tab[i][j]);
    }
    printf("\n");
  }
}

void afficher_arete(arete a) {
  printf("(%d %d) - (%d %d)\n", a.x1, a.y1, a.x2, a.y2);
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
  SDL_Rect src = {0, 0, TILE_SIZE, TILE_SIZE};

  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      int val = matrice[y][x]; // Valeur dans la matrice (entre 0 et 15)
      int col;
      int row;
      switch (val) {
      case 0: // Pas de mur
        col = 2;
        row = 3;
        break;
      case 1: // Mur en haut
        col = 2;
        row = 5;
        break;
      case 2: // Mur à droite
        col = 1;
        row = 3;
        break;
      case 3: // Mur en haut et à droite
        col = 3;
        row = 0;
        break;
      case 4: // Mur en bas
        col = 1;
        row = 5;
        break;
      case 5: // Mur en haut et en bas
        col = 7;
        row = 0;
        break;
      case 6: // Mur en bas et à droite
        col = 3;
        row = 1;
        break;
      case 7: // Mur en haut, en bas et à droite
        col = 2;
        row = 2;
        break;
      case 8: // Mur à gauche
        col = 0;
        row = 3;
        break;
      case 9: // Mur en haut et à gauche
        col = 2;
        row = 0;
        break;
      case 10: // Mur à gauche et à droite
        col = 0;
        row = 2;
        break;
      case 11: // Mur en haut, à gauche et à droite
        col = 5;
        row = 2;
        break;
      case 12: // Mur en bas et à gauche
        col = 2;
        row = 1;
        break;
      case 13: // Mur en haut, en bas et à gauche
        col = 3;
        row = 2;
        break;
      case 14: // Mur en bas, à gauche et à droite
        col = 4;
        row = 2;
        break;
      case 15: // Mur partout
        col = 6;
        row = 3;
        break;
      default:
        col = 7;
        row = 6;
        break;
      }

      src.x = col * TILE_SIZE;
      src.y = row * TILE_SIZE;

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
                          int y2, int largeur) { // Pour faire des lignes larges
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

int main() {
  srand(time(NULL));

  arete aretes[HEIGHT * WIDTH * 2];
  int nb_ar = 0;
  int matrice[WIDTH][HEIGHT];
  char laby[2 * HEIGHT + 1][2 * WIDTH + 1];
  int numero_case_sortie;
  int affichage_distances = 0;
  int affichage_chemin = 0;

  int noeud_joueur = (HEIGHT / 2) * WIDTH + (WIDTH / 2) - 1;
  ; // Position du joueur (au milieu du labyrinthe)
  remplir_matrice(matrice);
  crea_laby(laby, aretes, &nb_ar, matrice, &numero_case_sortie, 0, 0.2);

  printf("%d\n", nb_ar);
  afficher_matrice(matrice);
  printf("Labyrinthe :\n");
  printlaby(laby);

  // Affichage avec les numéros de noeuds
  /*
  printf("Labyrinthe avec numéros de noeuds :\n");
  for (int x = 0; x < HEIGHT; x++) {
    for (int y = 0; y < WIDTH; y++) {
      printf("%2d ", x * WIDTH + y);
    }
    printf("\n");
  }
  */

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
      a_star(aretes, nb_ar, noeud_joueur, numero_case_sortie, euclidienne,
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
          for (int i = 0; i < taille_chemin; i++) {

            printf("%d ", chemin[i]);
          }
          printf("\n");
        }
        if (e.key.keysym.sym == SDLK_a) {
          affichage_chemin = !affichage_chemin;
          printf("Chemin du joueur vers la sortie :\n");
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
      afficher_chemin(renderer, chemin, taille_chemin);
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
