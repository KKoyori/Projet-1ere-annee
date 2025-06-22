#include "../parcours/bfs.h"
#include "../parcours/a_star.h"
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

void initialiser_partition(part partitions[], int size)
{
  for (int i = 0; i < size; i++)
  {
    partitions[i].parent = i;
    partitions[i].hauteur = 1;
  }
}

int trouver_racine(part partitions[], int i)
{
  if (partitions[i].parent != i)
  {
    return trouver_racine(partitions, partitions[i].parent);
  }
  return partitions[i].parent;
}

void fusion(part partitions[], int x, int y)
{
  int rX = trouver_racine(partitions, x);
  int rY = trouver_racine(partitions, y);

  if (rX == rY)
    return;

  if (partitions[rX].hauteur < partitions[rY].hauteur)
  {
    partitions[rX].parent = rY;
  }
  else if (partitions[rX].hauteur > partitions[rY].hauteur)
  {
    partitions[rY].parent = rX;
  }
  else
  {
    partitions[rY].parent = rX;
    partitions[rX].hauteur++;
  }
}

void fisheryate(arete aretes[], int n)
{
  for (int i = n - 1; i > 0; i--)
  {
    int j = rand() % (i + 1);
    arete temp = aretes[i];
    aretes[i] = aretes[j];
    aretes[j] = temp;
  }
}

int comp_ar(arete a)
{
  int x1 = a.x1;
  int y1 = a.y1;
  int x2 = a.x2;
  int y2 = a.y2;
  if (x1 == x2)
  {
    if (y1 > y2)
    {
      return 1;
    }
    else
    {
      return 0;
    }
  }
  else
  {
    if (x1 > x2)
    {
      return 3;
    }
    else
    {
      return 2;
    }
  }
}

void afficher_aretes(arete *arretes, int nb_ar)
{
  printf("Liste des arêtes (%d) :\n", nb_ar);
  for (int i = 0; i < nb_ar; i++)
  {
    printf("Arête %d : (%d, %d) <-> (%d, %d), poids = %d\n",
           i, arretes[i].x1, arretes[i].y1,
           arretes[i].x2, arretes[i].y2,
           arretes[i].weight);
  }
}

void remplir_matrice(int tab[WIDTH][HEIGHT])
{
  for (int i = 0; i < HEIGHT; i++)
  {
    for (int j = 0; j < WIDTH; j++)
    {
      tab[i][j] = 15; // Tous les murs au départ
    }
  }
}

void afficher_matrice(int tab[WIDTH][HEIGHT])
{
  for (int i = 0; i < HEIGHT; i++)
  {
    for (int j = 0; j < WIDTH; j++)
    {
      printf("%2d ", tab[i][j]);
    }
    printf("\n");
  }
}

void printlaby(char laby[2 * HEIGHT + 1][2 * WIDTH + 1])
{
  for (int x = 0; x < 2 * HEIGHT + 1; x++)
  {
    for (int y = 0; y < 2 * WIDTH + 1; y++)
    {
      printf("%s", laby[x][y] == '#' ? "█" : " ");
    }
    printf("\n");
  }
}

void crea_laby_cycle(char laby[2 * HEIGHT + 1][2 * WIDTH + 1],
                     arete aretes[HEIGHT * WIDTH * 2], int *nb_ar,
                     int matrice[WIDTH][HEIGHT], float p, int *noeud_depart, int *noeud_sortie)
{
  int nb_arete = 0;

  for (int y = 0; y < HEIGHT; y++)
  {
    for (int x = 0; x < WIDTH; x++)
    {
      if (x < WIDTH - 1)
      {
        aretes[nb_arete++] = (arete){x, y, x + 1, y, rand() % 5};
      }
      if (y < HEIGHT - 1)
      {
        aretes[nb_arete++] = (arete){x, y, x, y + 1, rand() % 5};
      }
    }
  }

  fisheryate(aretes, nb_arete);

  part partitions[WIDTH * HEIGHT];
  initialiser_partition(partitions, WIDTH * HEIGHT);

  for (int y = 0; y < 2 * HEIGHT + 1; y++)
  {
    for (int x = 0; x < 2 * WIDTH + 1; x++)
    {
      laby[y][x] = (y % 2 == 0 || x % 2 == 0) ? '#' : ' ';
    }
  }

  int i = 0;
  while (i != nb_arete)
  {
    arete e = aretes[i];
    int case1 = e.x1 * WIDTH + e.y1;
    int case2 = e.x2 * WIDTH + e.y2;
    float alpha = (float)rand() / RAND_MAX;

    if (trouver_racine(partitions, case1) != trouver_racine(partitions, case2) || alpha < p)
    {
      if (trouver_racine(partitions, case1) != trouver_racine(partitions, case2))
      {
        fusion(partitions, case1, case2);
      }

      int test = comp_ar(e);
      switch (test)
      {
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

      if (e.y1 != e.y2)
        laby[2 * e.x1 + 1][2 * e.y1 + 2] = ' ';
      else
        laby[2 * e.x1 + 2][2 * e.y1 + 1] = ' ';

      i++;
    }
    else
    {
      aretes[i] = aretes[nb_arete - 1];
      nb_arete--;
    }
  }

  *nb_ar = nb_arete;

  // Ajout d'une sortie aléatoire
  int x_sortie, y_sortie, rdm;
  int pos_arete = rand() % 4;
  switch (pos_arete)
  {
  case 0:
    rdm = 2 * (rand() % WIDTH) + 1;
    laby[0][rdm] = ' ';
    x_sortie = 0;
    y_sortie = rdm;
    break;
  case 1:
    rdm = 2 * (rand() % WIDTH) + 1;
    laby[2 * HEIGHT][rdm] = ' ';
    x_sortie = 2 * HEIGHT;
    y_sortie = rdm;
    break;
  case 2:
    rdm = 2 * (rand() % HEIGHT) + 1;
    laby[rdm][0] = ' ';
    x_sortie = rdm;
    y_sortie = 0;
    break;
  case 3:
    rdm = 2 * (rand() % HEIGHT) + 1;
    laby[rdm][2 * WIDTH] = ' ';
    x_sortie = rdm;
    y_sortie = 2 * WIDTH;
    break;
  }

  printf("Coordonnées sortie laby : (%d %d)\n", x_sortie, y_sortie);

  if (x_sortie == 0)
  {
    y_sortie /= 2;
    matrice[x_sortie][y_sortie] -= 1;
  }
  else if (x_sortie == 2 * HEIGHT)
  {
    x_sortie = HEIGHT - 1;
    y_sortie /= 2;
    matrice[x_sortie][y_sortie] -= 4;
  }
  else if (y_sortie == 0)
  {
    x_sortie /= 2;
    matrice[x_sortie][y_sortie] -= 8;
  }
  else
  {
    y_sortie = WIDTH - 1;
    x_sortie /= 2;
    matrice[x_sortie][y_sortie] -= 2;
  }
  // Point de départ fixe
  int x_depart = 0;
  int y_depart = 0;
  *noeud_depart = x_depart * WIDTH + y_depart;

  // Déjà fait plus haut :
  *noeud_sortie = x_sortie * WIDTH + y_sortie;

  printf("Coordonnées sortie matrice : (%d %d)\n", x_sortie, y_sortie);
}

void charger_textures(SDL_Renderer *renderer, SDL_Texture *textures[16])
{
  char filename[40];
  for (int i = 0; i < 16; i++)
  {
    sprintf(filename, "sprite_classique/%d.png", i);
    SDL_Surface *surface = IMG_Load(filename);
    if (!surface)
    {
      printf("Erreur chargement %s: %s\n", filename, IMG_GetError());
      exit(1);
    }
    textures[i] = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
  }
}

void afficher_labyrinthe(SDL_Renderer *renderer, SDL_Texture *textures[16],
                         int matrice[WIDTH][HEIGHT])
{
  SDL_Rect dest;
  dest.w = TILE_SIZE;
  dest.h = TILE_SIZE;

  for (int y = 0; y < HEIGHT; y++)
  {
    for (int x = 0; x < WIDTH; x++)
    {
      int val = matrice[y][x];
      dest.x = x * TILE_SIZE;
      dest.y = y * TILE_SIZE;
      SDL_RenderCopy(renderer, textures[val], NULL, &dest);
    }
  }
}

int main()
{
  srand(time(NULL));
  int noeud_joueur, numero_case_sortie;

  arete aretes[HEIGHT * WIDTH * 2];
  int nb_ar = 0;
  int matrice[WIDTH][HEIGHT];
  char laby[2 * HEIGHT + 1][2 * WIDTH + 1];
  remplir_matrice(matrice);
  crea_laby_cycle(laby, aretes, &nb_ar, matrice, 0.2, &noeud_joueur, &numero_case_sortie);

  printf("%d\n", nb_ar);
  afficher_matrice(matrice);
  printf("Labyrinthe :\n");
  printlaby(laby);
  afficher_aretes(aretes, nb_ar);

  int chemin_a_etoile[NMAX];
  int index_chemin_star = a_star(aretes, nb_ar, noeud_joueur, numero_case_sortie, euclidienne, chemin_a_etoile);

  for (int i = 0; i < index_chemin_star; i++)
  {
    printf("%d\n", chemin_a_etoile[i]);
  }

  SDL_Init(SDL_INIT_VIDEO);
  IMG_Init(IMG_INIT_PNG);

  SDL_Window *window = SDL_CreateWindow("Labyrinthe", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                        WIDTH * TILE_SIZE, HEIGHT * TILE_SIZE, 0);
  SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  SDL_Texture *textures[16];
  charger_textures(renderer, textures);

  SDL_Event e;
  int quit = 0;
  while (!quit)
  {
    while (SDL_PollEvent(&e))
    {
      if (e.type == SDL_QUIT)
        quit = 1;
    }
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);
    afficher_labyrinthe(renderer, textures, matrice);
    SDL_RenderPresent(renderer);
  }

  for (int i = 0; i < 16; i++)
  {
    SDL_DestroyTexture(textures[i]);
  }

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  IMG_Quit();
  SDL_Quit();

  return 0;
}
