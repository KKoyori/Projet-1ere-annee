#ifndef LABY_GAME_H
#define LABY_GAME_H

#include "../parcours/a_star.h"
#include "../parcours/algo2.h"
#include "../parcours/bfs.h"
#include "../parcours/dijkstra.h"
#include "../parcours/fisher-yate.h"
#include "afficher_laby.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TILE_SIZE 96

#define FRAME_WIDTH 32
#define FRAME_HEIGHT 32
#define FRAME_COUNT 4
#define ANIMATION_SPEED 100 // Millisecondes par frame

#define ATTACK_FRAME_COUNT 4
#define ATTACK_FRAME_W 16
#define ATTACK_FRAME_H 16
#define ATTACK_DURATION_MS 200

#define NUM_COINS 10

#define PLAYER_SIZE (TILE_SIZE * 3 / 4)

#define BIRD_FRAME_WIDTH 16
#define BIRD_FRAME_HEIGHT 16
#define BIRD_FRAME_COUNT 2
#define BIRD_ANIM_SPEED 800
#define BIRD_FLY_CHANCE 20000
#define BIRD_SPEED 0.2f

#define FANTOME_WIDTH 32
#define FANTOME_HEIGHT 32
#define FANTOME_SCALE 2
#define NB_FRAMES 8
#define FANTOME_MOVE_DURATION 400

#define CLOUD_HEIGHT 45
#define CLOUD_WIDTH 100
#define CLOUD_SCALE 3

#define TILE_SIZE_LADDER 16

#define GOBELIN_WIDTH 64
#define GOBELIN_HEIGHT 64
#define GOBELIN_SCALE 2
#define NB_FRAMES_GOBELIN 8
#define GOBELIN_MOVE_DURATION 200
#define DELAI_GOBELIN 0

typedef struct {
  int cx, cy;
  int alive;
} Coin;

typedef struct {
  int x, y;
  int alive;
} Champi;

typedef struct {
  int largeur;
  int hauteur;
  Uint32 *pixels;
  SDL_PixelFormat *format;
} Image;

typedef struct {
  float x;
  float y;
} PointComplexe;

typedef PointComplexe (*Transformation)(PointComplexe z_p, PointComplexe z0,
                                        double theta_max, double d0, double d1,
                                        double dmax);

extern Coin coins[NUM_COINS];

extern int pickup_px[NUM_COINS];
extern int pickup_py[NUM_COINS];
extern int pickup_frame[NUM_COINS];
extern int pickup_active[NUM_COINS];

extern int coins_collected;

extern int attaque_en_cours;
extern uint32_t debut_attaque;
extern int atk_dx, atk_dy;
extern double atk_angle;
extern SDL_RendererFlip atk_flip;

extern float bird_x, bird_y, bird_dx, bird_dy;
extern int bird_node, bird_flying, bird_current_frame, bird_direction;
extern uint32_t bird_last_frame_time, bird_disappear_time, bird_land_time;
extern int bird_landed, bird_waiting_respawn;
extern const Uint32 PICKUP_DELAY;

typedef struct {
  float cloud_x, cloud_y;
  float cloud_speed;
} Cloud;

SDL_Texture *charger_textures(SDL_Renderer *r, const char *file);
SDL_Color get_gradient_color(int value, int max);

/* nuages */
void afficher_nuage(SDL_Renderer *r, SDL_Texture *t, int frame, const Cloud *n);
void update_nuage(Cloud *n, float dt, int screen_w_px);

/* joueur */
void afficher_joueur(SDL_Renderer *r, SDL_Texture *t, float x, float y,
                     int frame, int orient);
void start_attack(int dx, int dy, Uint32 now);

/* oiseau */
void init_bird_position(void);
void bird_fly_to_random_point(void);
void afficher_bird(SDL_Renderer *r, SDL_Texture *t);

/* fantôme */
void afficher_fantome(SDL_Renderer *r, SDL_Texture *tex, int frame, float px,
                      float py);
void afficher_ecran_victoire(SDL_Renderer *renderer, TTF_Font *font);
void afficher_ecran_defaite(SDL_Renderer *renderer, TTF_Font *font);
void afficher_gobelin(SDL_Renderer *r, SDL_Texture *tex, int frame, float px,
                      float py);
Image gen_image(int largeur, int hauteur, SDL_PixelFormat *format);
PointComplexe rotation_classique(PointComplexe z_p, PointComplexe z0,
                                 double theta_max, double d0, double d1,
                                 double dmax);
PointComplexe rotation_inverse(PointComplexe z_p, PointComplexe z0,
                               double theta_max, double d0, double d1,
                               double dmax);
void applique_transformation(Image originale, Image destination,
                             PointComplexe z0, Transformation transformation,
                             double theta_max, double d0, double d1,
                             double dmax, Uint32 couleur_defaut);
void rotate_window(SDL_Renderer *renderer, int largeur, int hauteur,
                   PointComplexe *z0, Transformation transformation,
                   double theta_max, double d0, double d1, double dmax,
                   Uint32 couleur_defaut);
#endif