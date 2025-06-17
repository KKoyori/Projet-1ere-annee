#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

// Définition des constantes
#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800
#define FRAME_WIDTH 128
#define FRAME_HEIGHT 128
#define NUM_FRAMES 8
#define SPRITE_SCALE 2
#define SPEED 4
#define FRAME_DELAY 50
#define NUM_LAYERS 7

#define ATTACK_FRAMES 4
#define ATTACK_FRAME_DELAY 100

typedef struct {
  SDL_Texture *texture;
  float speed;
  float offset;
} Layer;

// Fonction pour charger une texture à partir d'un fichier
SDL_Texture *load_texture(const char *path, SDL_Renderer *renderer) {
  SDL_Surface *surface = IMG_Load(path);
  if (!surface) {
    SDL_Log("IMG_Load Error for %s: %s", path, IMG_GetError());
    return NULL;
  }
  SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
  SDL_FreeSurface(surface);
  return texture;
}

int main(int argc, char *argv[]) {
  SDL_Init(SDL_INIT_VIDEO);
  IMG_Init(IMG_INIT_PNG);

  SDL_Window *window = SDL_CreateWindow(
      "Parallax Slime", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
      SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);

  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  Layer layers[NUM_LAYERS];
  char bg_path[20];
  for (int i = 0; i < NUM_LAYERS; i++) {
    snprintf(bg_path, sizeof(bg_path), "bg/%d.png", i + 1);
    layers[i].texture = load_texture(bg_path, renderer);
    layers[i].speed = 0.1f + i * 0.2f;
    layers[i].offset = 0;
  }

  SDL_Texture *idle_texture = load_texture("perso/Idle.png", renderer);
  SDL_Texture *walk_texture = load_texture("perso/Walk.png", renderer);
  SDL_Texture *attack_texture = load_texture("perso/Attack_3.png", renderer);

  if (!idle_texture || !walk_texture || !attack_texture) {
    SDL_Log("Erreur chargement textures.");
    return 1;
  }

  SDL_Rect src_rect = {0, 0, FRAME_WIDTH, FRAME_HEIGHT};
  SDL_Rect dst_rect = {SCREEN_WIDTH / 2 - (FRAME_WIDTH * SPRITE_SCALE) / 2,
                       SCREEN_HEIGHT - FRAME_HEIGHT * SPRITE_SCALE,
                       FRAME_WIDTH * SPRITE_SCALE, FRAME_HEIGHT * SPRITE_SCALE};

  int frame = 0, attack_frame = 0;
  Uint32 last_frame_time = SDL_GetTicks();
  Uint32 last_attack_time = SDL_GetTicks();

  bool flip = false, walking = false, attacking = false;
  bool running = true;

  while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = false;
      }
      if (event.type == SDL_KEYDOWN) {
        if (event.key.keysym.sym == SDLK_ESCAPE) {
          running = false;
        }
        if (event.key.keysym.sym == SDLK_SPACE && !attacking) {
          attacking = true;
          attack_frame = 0;
          last_attack_time = SDL_GetTicks();
        }
      }
    }

    const Uint8 *keystates = SDL_GetKeyboardState(NULL);
    walking = false;
    float direction = 0;

    if (!attacking) {
      if (keystates[SDL_SCANCODE_LEFT]) {
        direction = 1;
        flip = true;
        walking = true;
      } else if (keystates[SDL_SCANCODE_RIGHT]) {
        direction = -1;
        flip = false;
        walking = true;
      }
    }

    for (int i = 0; i < NUM_LAYERS; i++) {
      layers[i].offset += direction * layers[i].speed * SPEED;
      if (layers[i].offset >= SCREEN_WIDTH)
        layers[i].offset -= SCREEN_WIDTH;
      if (layers[i].offset <= -SCREEN_WIDTH)
        layers[i].offset += SCREEN_WIDTH;
    }

    Uint32 current_time = SDL_GetTicks();

    if (walking && current_time > last_frame_time + FRAME_DELAY) {
      frame = (frame + 1) % NUM_FRAMES;
      last_frame_time = current_time;
    }

    if (attacking && current_time > last_attack_time + ATTACK_FRAME_DELAY) {
      attack_frame++;
      if (attack_frame >= ATTACK_FRAMES) {
        attacking = false;
        attack_frame = 0;
      }
      last_attack_time = current_time;
    }

    SDL_RenderClear(renderer);

    for (int i = 0; i < NUM_LAYERS; i++) {
      int layer_w, layer_h;
      SDL_QueryTexture(layers[i].texture, NULL, NULL, &layer_w, &layer_h);
      SDL_Rect layer_rect = {0, SCREEN_HEIGHT - layer_h, layer_w, layer_h};

      for (int j = -1; j <= SCREEN_WIDTH / layer_w + 1; j++) {
        layer_rect.x = j * layer_w + (int)layers[i].offset;
        SDL_RenderCopy(renderer, layers[i].texture, NULL, &layer_rect);
      }
    }

    src_rect.x = (attacking ? attack_frame : frame) * FRAME_WIDTH;
    SDL_Texture *current_texture = attacking ? attack_texture
                                   : walking ? walk_texture
                                             : idle_texture;

    SDL_RenderCopyEx(renderer, current_texture, &src_rect, &dst_rect, 0, NULL,
                     flip ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);

    SDL_RenderPresent(renderer);
    SDL_Delay(10);
  }

  for (int i = 0; i < NUM_LAYERS; i++) {
    SDL_DestroyTexture(layers[i].texture);
  }
  SDL_DestroyTexture(idle_texture);
  SDL_DestroyTexture(walk_texture);
  SDL_DestroyTexture(attack_texture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  IMG_Quit();
  SDL_Quit();

  return 0;
}
