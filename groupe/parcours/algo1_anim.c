#include "algo1.h"
#include "fisher-yate.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TILE_SIZE 64
#define WIDTH 10
#define HEIGHT 10

SDL_Texture *charger_texture(SDL_Renderer *renderer, const char *filename) {
  SDL_Surface *surface = IMG_Load(filename);
  if (!surface) {
    printf("Erreur chargement %s: %s\n", filename, IMG_GetError());
    exit(1);
  }
  SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
  SDL_FreeSurface(surface);
  return texture;
}

void afficher_labyrinthe(SDL_Renderer *renderer, int laby[HEIGHT][WIDTH],
                         bool visited[HEIGHT][WIDTH],
                         SDL_Texture *tile_texture) {
  SDL_Rect dest = {0, 0, TILE_SIZE, TILE_SIZE};

  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      dest.x = x * TILE_SIZE;
      dest.y = y * TILE_SIZE;

      if (visited[y][x]) {
        SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
      } else {
        SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
      }
      SDL_RenderFillRect(renderer, &dest);

      if (tile_texture) {
        SDL_RenderCopy(renderer, tile_texture, NULL, &dest);
      }
    }
  }
}

void afficher_joueur(SDL_Renderer *renderer, SDL_Texture *player_texture, int x,
                     int y) {
  SDL_Rect src = {0, 0, 32, 32};
  SDL_Rect dest = {x * TILE_SIZE, y * TILE_SIZE, TILE_SIZE, TILE_SIZE};

  SDL_RenderCopy(renderer, player_texture, &src, &dest);
}

void afficher_connaissances(SDL_Renderer *renderer,
                            int distance[HEIGHT][WIDTH]) {
  SDL_Color color;
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (distance[y][x] != INT_MAX) {
        float ratio = (float)distance[y][x] / (WIDTH * HEIGHT);
        color.r = (Uint8)(255 * ratio);
        color.g = (Uint8)(255 * (1 - ratio));
        color.b = 0;
        color.a = 255;

        SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
        SDL_Rect rect = {x * TILE_SIZE, y * TILE_SIZE, TILE_SIZE, TILE_SIZE};
        SDL_RenderFillRect(renderer, &rect);
      }
    }
  }
}

int main(int argc, char *argv[]) {
  srand(time(NULL));

  // Initialisation SDL
  if (SDL_Init(SDL_INIT_VIDEO) != 0) {
    fprintf(stderr, "Erreur SDL_Init: %s\n", SDL_GetError());
    return EXIT_FAILURE;
  }

  SDL_Window *window =
      SDL_CreateWindow("Labyrinthe", SDL_WINDOWPOS_CENTERED,
                       SDL_WINDOWPOS_CENTERED, 800, 600, SDL_WINDOW_SHOWN);
  if (!window) {
    fprintf(stderr, "Erreur SDL_CreateWindow: %s\n", SDL_GetError());
    SDL_Quit();
    return EXIT_FAILURE;
  }

  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
  if (!renderer) {
    fprintf(stderr, "Erreur SDL_CreateRenderer: %s\n", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    return EXIT_FAILURE;
  }

  // Initialisation des directions
  const int dx[] = {1, 0, -1, 0};
  const int dy[] = {0, 1, 0, -1};
  const int directionValues[] = {4, 2, 1, 8};

  // Déclarations des tableaux et variables
  int laby[MAX_SIZE][MAX_SIZE] = {0};
  int distance[MAX_SIZE][MAX_SIZE] = {0};
  bool visited[MAX_SIZE][MAX_SIZE] = {false};

  int mat[HEIGHT][WIDTH];
  char txt[2 * HEIGHT + 1][2 * WIDTH + 1];
  Arete aretes[HEIGHT * WIDTH * 2];
  int nb_aretes;
  int sortie;

  // Variables de départ et destination
  int startX = 0, startY = 0;
  int destX, destY;

  // Génération du labyrinthe
  remplir_matrice(mat);
  crea_laby(txt, aretes, &nb_aretes, mat, &sortie, startX, startY, &destX,
            &destY);

  // Conversion du tableau temporaire en tableau global
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      laby[i][j] = mat[i][j];
    }
  }

  Point start = {startX, startY};
  Point destination = {destX, destY};

  // Algorithme principal
  algo1(laby, distance, visited, start, destination, dx, dy, directionValues);

  // Boucle d'affichage SDL
  bool running = true;
  SDL_Event event;

  while (running) {
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = false;
      }
    }

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    afficher_labyrinthe(renderer, txt);

    SDL_RenderPresent(renderer);
  }

  // Nettoyage SDL
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();

  return EXIT_SUCCESS;
}
