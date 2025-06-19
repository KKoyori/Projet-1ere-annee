#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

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

void initialiser_partition(part partitions[], int size) {
  for (int i = 0; i < size; i++) {
    partitions[i].parent = i;
    partitions[i].hauteur = 1;
  }
}

int trouver_racine(part partitions[], int i) {
  if (partitions[i].parent != i)
    return trouver_racine(partitions, partitions[i].parent);
  return partitions[i].parent;
}

void fusion(part partitions[], int x, int y) {
  int rX = trouver_racine(partitions, x);
  int rY = trouver_racine(partitions, y);

  if (rX == rY)
    return;

  if (partitions[rX].hauteur < partitions[rY].hauteur)
    partitions[rX].parent = rY;
  else if (partitions[rX].hauteur > partitions[rY].hauteur)
    partitions[rY].parent = rX;
  else {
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
  else
    return (a.x1 > a.x2) ? 3 : 2;
}

void crea_laby(arete aretes[HEIGHT * WIDTH * 2], int *nb_ar,
               int matrice[WIDTH][HEIGHT]) {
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

  int i = 0;
  while (i != nb_arete + 1) {
    arete e = aretes[i];
    int case1 = e.x1 * WIDTH + e.y1;
    int case2 = e.x2 * WIDTH + e.y2;

    if (trouver_racine(partitions, case1) !=
        trouver_racine(partitions, case2)) {
      fusion(partitions, case1, case2);
      i++;

      int test = comp_ar(e);
      switch (test) {
      case 0:
        matrice[e.x1][e.y1] -= droite;
        matrice[e.x2][e.y2] -= gauche;
        break;
      case 1:
        matrice[e.x1][e.y1] -= gauche;
        matrice[e.x2][e.y2] -= droite;
        break;
      case 2:
        matrice[e.x1][e.y1] -= bas;
        matrice[e.x2][e.y2] -= haut;
        break;
      case 3:
        matrice[e.x1][e.y1] -= haut;
        matrice[e.x2][e.y2] -= bas;
        break;
      }
    } else {
      aretes[i] = aretes[nb_arete];
      nb_arete--;
    }
  }

  *nb_ar = nb_arete;

  // Génération d'une sortie (facultatif visuellement)
  int rdm = rand() % 4;
  int x = rand() % WIDTH;
  int y = rand() % HEIGHT;
  switch (rdm) {
  case 0:
    matrice[x][0] -= haut;
    break;
  case 1:
    matrice[x][HEIGHT - 1] -= bas;
    break;
  case 2:
    matrice[0][y] -= gauche;
    break;
  case 3:
    matrice[WIDTH - 1][y] -= droite;
    break;
  }
}

void remplir_matrice(int tab[WIDTH][HEIGHT]) {
  for (int i = 0; i < WIDTH; i++)
    for (int j = 0; j < HEIGHT; j++)
      tab[i][j] = 15;
}

void charger_sprites(SDL_Texture *sprites[16], SDL_Renderer *renderer) {
  char chemin[64];
  for (int i = 0; i < 16; i++) {
    sprintf(chemin, "sprite swamp/1 Tiles/%d.png", i);

    SDL_Surface *surf = IMG_Load(chemin);
    if (!surf) {
      fprintf(stderr, "Erreur chargement %s: %s\n", chemin, IMG_GetError());
      exit(1);
    }
    sprites[i] = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_FreeSurface(surf);
  }
}

void afficher_labyrinthe(SDL_Renderer *renderer, SDL_Texture *sprites[16],
                         int matrice[WIDTH][HEIGHT]) {
  SDL_Rect dst = {0, 0, 32, 32};
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      dst.x = x * 32;
      dst.y = y * 32;
      SDL_RenderCopy(renderer, sprites[matrice[x][y]], NULL, &dst);
    }
  }
}

int main() {
  srand(time(NULL));

  // Initialisation SDL
  if (SDL_Init(SDL_INIT_VIDEO) < 0 ||
      !(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
    fprintf(stderr, "Erreur SDL: %s\n", SDL_GetError());
    return 1;
  }

  SDL_Window *window = SDL_CreateWindow("Labyrinthe", SDL_WINDOWPOS_CENTERED,
                                        SDL_WINDOWPOS_CENTERED, WIDTH * 32,
                                        HEIGHT * 32, SDL_WINDOW_SHOWN);
  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  // Chargement des sprites
  SDL_Texture *sprites[16];
  charger_sprites(sprites, renderer);

  // Génération du labyrinthe
  int matrice[WIDTH][HEIGHT];
  arete aretes[WIDTH * HEIGHT * 2];
  int nb_ar = 0;

  remplir_matrice(matrice);
  crea_laby(aretes, &nb_ar, matrice);

  // Boucle d'affichage
  int running = 1;
  SDL_Event e;
  while (running) {
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT)
        running = 0;
    }

    SDL_RenderClear(renderer);
    afficher_labyrinthe(renderer, sprites, matrice);
    SDL_RenderPresent(renderer);
  }

  // Nettoyage
  for (int i = 0; i < 16; i++)
    SDL_DestroyTexture(sprites[i]);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  IMG_Quit();
  SDL_Quit();

  return 0;
}
