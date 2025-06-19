#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define DIRS 4

typedef struct {
    int x1, y1, x2, y2;
} arete;

