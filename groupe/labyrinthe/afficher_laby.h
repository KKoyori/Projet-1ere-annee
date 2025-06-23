#ifndef AFFICHER_LABY_H
#define AFFICHER_LABY_H

#define WIDTH 10  // Largeur du labyrinthe
#define HEIGHT 10 // Hauteur du labyrinthe
#define TILE_SIZE 96

#include "../parcours/a_star.h"
#include "../parcours/bfs.h"
#include "../parcours/fisher-yate.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void afficher_labyrinthe(SDL_Renderer *renderer, SDL_Texture *tileset,
                         int matrice[WIDTH][HEIGHT]);

#endif