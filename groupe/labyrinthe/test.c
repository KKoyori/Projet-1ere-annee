#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define TILE_SIZE 32

#define haut 1
#define droite 2
#define bas 4
#define gauche 8

typedef struct {
  int x1, y1, x2, y2;
  int weight;
} arete;

typedef struct {
  int parent;
  int hauteur;
} part;

SDL_Texture *sprites[16];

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

void fisheryate(arete aretes[], int n) {
  for (int i = n - 1; i > 0; i--) {
    int j = rand() % (i + 1);
    arete temp = aretes[i];
    aretes[i] = aretes[j];
    aretes[j] = temp;
  }
}

int comp_ar(arete a) {
  if (a.x1 == a.x2)
    return (a.y1 > a.y2) ? 1 : 0;
  return (a.x1 > a.x2) ? 3 : 2;
}

void remplir_matrice(int tab[WIDTH][HEIGHT]) {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      tab[i][j] = 15;
    }
  }
}

void crea_laby(int matrice[WIDTH][HEIGHT]) {
  arete aretes[HEIGHT * WIDTH * 2];
  int nb_arete = 0;
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x < WIDTH - 1)
        aretes[nb_arete++] = (arete){x, y, x + 1, y, rand()};
      if (y < HEIGHT - 1)
        aretes[nb_arete++] = (arete){x, y, x, y + 1, rand()};
    }
  }
  fisheryate(aretes, nb_arete);
  part partitions[WIDTH * HEIGHT];
  initialiser_partition(partitions, WIDTH * HEIGHT);

  for (int i = 0; i < nb_arete; i++) {
    arete e = aretes[i];
    int case1 = e.x1 + e.y1 * WIDTH;
    int case2 = e.x2 + e.y2 * WIDTH;
    if (trouver_racine(partitions, case1) !=
        trouver_racine(partitions, case2)) {
      fusion(partitions, case1, case2);
      int test = comp_ar(e);
      switch (test) {
      case 0:
        matrice[e.x1][e.y1] -= 2;
        matrice[e.x2][e.y2] -= 8;
        break;
      case 1:
        matrice[e.x1][e.y1] -= 8;
        matrice[e.x2][e.y2] -= 2;
        break;
      case 2:
        matrice[e.x1][e.y1] -= 4;
        matrice[e.x2][e.y2] -= 1;
        break;
      case 3:
        matrice[e.x1][e.y1] -= 1;
        matrice[e.x2][e.y2] -= 4;
        break;
      }
    }
  }
}

int init_SDL(SDL_Window **win, SDL_Renderer **rend) {
  if (SDL_Init(SDL_INIT_VIDEO) < 0)
    return 0;
  if (!IMG_Init(IMG_INIT_PNG))
    return 0;
  *win = SDL_CreateWindow("Labyrinthe", SDL_WINDOWPOS_CENTERED,
                          SDL_WINDOWPOS_CENTERED, WIDTH * TILE_SIZE,
                          HEIGHT * TILE_SIZE, SDL_WINDOW_SHOWN);
  *rend = SDL_CreateRenderer(*win, -1, SDL_RENDERER_ACCELERATED);
  return (*win && *rend);
}

int charger_sprites(SDL_Renderer *renderer) {
  char path[64];
  for (int i = 0; i < 16; i++) {
    sprintf(path, "sprites/%d.png", i);
    SDL_Surface *surf = IMG_Load(path);
    if (!surf)
      return 0;
    sprites[i] = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_FreeSurface(surf);
    if (!sprites[i])
      return 0;
  }
  return 1;
}

void afficher_labyrinthe(SDL_Renderer *renderer, int matrice[WIDTH][HEIGHT]) {
  SDL_Rect dest = {0, 0, TILE_SIZE, TILE_SIZE};
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      dest.x = x * TILE_SIZE;
      dest.y = y * TILE_SIZE;
      SDL_RenderCopy(renderer, sprites[matrice[x][y]], NULL, &dest);
    }
  }
}

void liberer_sprites() {
  for (int i = 0; i < 16; i++) {
    if (sprites[i])
      SDL_DestroyTexture(sprites[i]);
  }
}

int main() {
  srand(time(NULL));
  int matrice[WIDTH][HEIGHT];
  remplir_matrice(matrice);
  crea_laby(matrice);

  SDL_Window *window = NULL;
  SDL_Renderer *renderer = NULL;
  if (!init_SDL(&window, &renderer))
    return 1;
  if (!charger_sprites(renderer))
    return 1;

  SDL_bool quit = SDL_FALSE;
  SDL_Event e;

  while (!quit) {
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT)
        quit = SDL_TRUE;
    }
    SDL_RenderClear(renderer);
    afficher_labyrinthe(renderer, matrice);
    SDL_RenderPresent(renderer);
    SDL_Delay(16);
  }

  liberer_sprites();
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  IMG_Quit();
  SDL_Quit();
  return 0;
}