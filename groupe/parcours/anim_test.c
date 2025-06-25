#include "../labyrinthe/afficher_laby.h"
#include "a_star.h"
#include "algo1.h"
#include "bfs.h"
#include "dijkstra.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10  // Largeur du labyrinthe
#define HEIGHT 10 // Hauteur du labyrinthe
#define TILE_SIZE 96

#define MAX_SIZE 100

#define haut 1
#define droite 2
#define bas 4
#define gauche 8

#define FRAME_WIDTH 32
#define FRAME_HEIGHT 32
#define FRAME_COUNT 4
#define ANIMATION_SPEED 100 // Millisecondes par frame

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

void afficher_chemin(SDL_Renderer *renderer, int *chemin, int taille_chemin_bfs,
                     int r, int g, int b) {
  SDL_SetRenderDrawColor(renderer, r, g, b,
                         255); // Rouge (on peut changer si jms)

  for (int i = 0; i < taille_chemin_bfs - 1; i++) {
    int node1 = chemin[i];
    int node2 = chemin[i + 1];

    int x1 = (node1 % WIDTH) * TILE_SIZE + TILE_SIZE / 2;
    int y1 = (node1 / WIDTH) * TILE_SIZE + TILE_SIZE / 2;
    int x2 = (node2 % WIDTH) * TILE_SIZE + TILE_SIZE / 2;
    int y2 = (node2 / WIDTH) * TILE_SIZE + TILE_SIZE / 2;

    dessiner_ligne_large(renderer, x1, y1, x2, y2, 6);
  }
}

void afficher_joueur(SDL_Renderer *renderer, SDL_Texture *joueur_texture,
                     int noeud_joueur, int current_frame) {
  int x = (noeud_joueur % WIDTH) * TILE_SIZE;
  int y = (noeud_joueur / WIDTH) * TILE_SIZE - 7;

  SDL_Rect src = {current_frame * FRAME_WIDTH, 0, FRAME_WIDTH, FRAME_HEIGHT};

  SDL_Rect dest = {x, y, TILE_SIZE, TILE_SIZE};

  SDL_RenderCopy(renderer, joueur_texture, &src, &dest);
}

void afficher_fruit(SDL_Renderer *renderer, SDL_Texture *fruit_texture,
                    int noeud_fruit) {
  int x = (noeud_fruit % WIDTH) * TILE_SIZE;
  int y = (noeud_fruit / WIDTH) * TILE_SIZE;

  // Rectangle source dans la sprite sheet
  SDL_Rect src = {0, 48, 16, 16}; // fruit rouge en bas à gauche

  // Rectangle de destination (à l'écran)
  SDL_Rect dest = {x + 11, y + 8, TILE_SIZE / 1.5,
                   TILE_SIZE / 1.5}; // étiré à la taille d'une case

  SDL_RenderCopy(renderer, fruit_texture, &src, &dest);
}

void afficher_connaissance(SDL_Renderer *renderer,
                           bool connaissance[HEIGHT][WIDTH]) {
  SDL_SetRenderDrawColor(renderer, 0, 0, 0,
                         150); // Couche sombre semi-transparente
  SDL_Rect rect;
  rect.w = TILE_SIZE;
  rect.h = TILE_SIZE;

  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (!connaissance[y][x]) {
        rect.x = x * TILE_SIZE;
        rect.y = y * TILE_SIZE;
        SDL_RenderFillRect(renderer, &rect);
      }
    }
  }
}

void mettre_a_jour_connaissance(int x, int y,
                                bool connaissance[HEIGHT][WIDTH]) {
  connaissance[y][x] = true;
  const int dx[] = {1, 0, -1, 0};
  const int dy[] = {0, 1, 0, -1};

  for (int i = 0; i < 4; i++) {
    int nx = x + dx[i];
    int ny = y + dy[i];
    if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
      connaissance[ny][nx] = true;
    }
  }
}

int main() {
  srand(time(NULL));

  bool connaissance[HEIGHT][WIDTH] = {false};

  int current_frame = 0;
  Uint32 last_frame_time = 0;

  arete aretes[HEIGHT * WIDTH * 2];
  int nb_ar = 0;
  int x_sortie_laby; // inutile mais pour mode textuel
  int y_sortie_laby; // inutile mais besoin pour mode textuel
  int numero_case_sortie;
  int affichage_distances = 0;
  int affichage_chemin = 0;

  int noeud_joueur = (HEIGHT / 2) * WIDTH + (WIDTH / 2) -
                     1; // Position du joueur (au milieu du labyrinthe)

  const int dx[] = {1, 0, -1, 0};
  const int dy[] = {0, 1, 0, -1};
  const int directionValues[] = {4, 2, 1, 8};
  int laby[MAX_SIZE][MAX_SIZE];
  int distance[MAX_SIZE][MAX_SIZE];
  bool visited[MAX_SIZE][MAX_SIZE];
  int mat[HEIGHT][WIDTH];
  remplir_matrice(mat);
  char txt[2 * HEIGHT + 1][2 * WIDTH + 1];
  int destination;

  int nb_aretes;

  crea_laby(txt, aretes, &nb_aretes, mat, &destination, 0, 0, &x_sortie_laby,
            &y_sortie_laby);

  int destX, destY;
  int startX = HEIGHT / 2;
  int startY = WIDTH / 2;
  int matrice[MAX_SIZE][MAX_SIZE] = {0};

  destX = destination / WIDTH;
  destY = destination % WIDTH;

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      laby[i][j] = mat[i][j];
    }
  }

  Point start = {startX, startY};
  Point dest = {destX, destY};

  int chemin_noeud[HEIGHT * WIDTH * 2];
  int taille_chemin_noeud;

  algo1(laby, distance, visited, start, dest, dx, dy, directionValues,
        chemin_noeud, &taille_chemin_noeud);

  int indice_pas = 0; // Position du joueur dans le chemin

  Uint32 last_move_time = SDL_GetTicks();
  const Uint32 MOVE_DELAY = 250; // délais en ms entre chaque déplacement

  SDL_Init(SDL_INIT_VIDEO);
  IMG_Init(IMG_INIT_PNG);
  TTF_Init();

  TTF_Font *font = TTF_OpenFont("../labyrinthe/KRUNCH.ttf", 32);
  if (!font) {
    printf("Erreur chargement police : %s\n", TTF_GetError());
    exit(1);
  }

  SDL_Window *window = SDL_CreateWindow(
      "Labyrinthe", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
      WIDTH * TILE_SIZE, HEIGHT * TILE_SIZE, 0);
  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  SDL_Texture *tileset =
      charger_textures(renderer, "../labyrinthe/Tileset.png");

  SDL_Texture *joueur_texture = IMG_LoadTexture(
      renderer, "../labyrinthe/sprite_perso/sprites/knight.png");
  if (!joueur_texture) {
    printf("Erreur chargement sprite joueur : %s\n", IMG_GetError());
    exit(1);
  }

  SDL_Texture *fruit_texture =
      IMG_LoadTexture(renderer, "../labyrinthe/sprite_perso/sprites/fruit.png");
  if (!fruit_texture) {
    printf("Erreur chargement image fruit : %s\n", IMG_GetError());
    exit(1);
  }

  SDL_Event e;
  int quit = 0;

  //--- Distances à partir de la destination ---
  int *distances = bfs_from_laby(aretes, nb_ar, destination);
  int distance_max = 0; // pour pouvoir faire le dégradé
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    if (distances[i] > distance_max)
      distance_max = distances[i];
  }

  int aretes_int[nb_ar][2];
  for (int i = 0; i < nb_ar; i++) {
    aretes_int[i][0] = aretes[i].x1 * WIDTH + aretes[i].y1;
    aretes_int[i][1] = aretes[i].x2 * WIDTH + aretes[i].y2;
  }

  indice_pas = 0;

  memset(connaissance, 0, sizeof(connaissance));
  mettre_a_jour_connaissance(noeud_joueur % WIDTH, noeud_joueur / WIDTH,
                             connaissance);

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
        if (e.key.keysym.sym == SDLK_b) { // Touche 'b' pour afficher le chemin
          affichage_chemin = !affichage_chemin;
        }
      }
    }
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);
    afficher_labyrinthe(renderer, tileset, mat);
    if (affichage_distances) {
      distances = bfs_from_laby(aretes, nb_ar, destination);
      for (int i = 0; i < WIDTH * HEIGHT; i++) {
        if (distances[i] > distance_max)
          distance_max = distances[i];
      }
      afficher_distances(renderer, font, distances, distance_max);
      // Distance des cases à partir de la sortie
      /*printf("Distances à partir de la sortie :\n");
      for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
          printf("%2d ", distances[i * WIDTH + j]);
        }
        printf("\n");
      }*/
    }

    if (affichage_chemin) {
      afficher_chemin(renderer, chemin_noeud, taille_chemin_noeud, 255, 0,
                      0); // chemin en rouge
    }
    Uint32 current_time = SDL_GetTicks();
    if (current_time > last_frame_time + ANIMATION_SPEED) {
      current_frame = (current_frame + 1) % FRAME_COUNT;
      last_frame_time = current_time;
    }
    afficher_fruit(renderer, fruit_texture, destination);
    afficher_joueur(renderer, joueur_texture, noeud_joueur, current_frame);

    // une animation pas-à-pas au rythme de ANIMATION_SPEED :
    Uint32 now = SDL_GetTicks();
    if (now - last_move_time >= MOVE_DELAY) {
      last_move_time = now;
      if (indice_pas < taille_chemin_noeud - 1) {
        noeud_joueur = chemin_noeud[++indice_pas];
        mettre_a_jour_connaissance(noeud_joueur % WIDTH, noeud_joueur / WIDTH,
                                   connaissance);

      } else {
        // arrivée, recalcule nouvelle destination + nouveau chemin
        do {
          destination = rand() % (WIDTH * HEIGHT);
        } while (destination == noeud_joueur);
        startX = destX;
        startY = destY;
        printf("%d %d &&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&\n", startX, startY);
        Point start = {startX, startY};
        destX = destination / WIDTH;
        destY = destination % WIDTH;
        Point dest = {destX, destY};

        algo1(laby, distance, visited, start, dest, dx, dy, directionValues,
              chemin_noeud, &taille_chemin_noeud);

        indice_pas = 0;
      }
    }
    afficher_fruit(renderer, fruit_texture, destination);
    afficher_joueur(renderer, joueur_texture, noeud_joueur, current_frame);

    // Affiche la couche noire pour les zones non découvertes
    afficher_connaissance(renderer, connaissance);

    SDL_RenderPresent(renderer);
  }

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_DestroyTexture(joueur_texture);
  IMG_Quit();
  SDL_Quit();
  TTF_Quit();

  return 0;
}
