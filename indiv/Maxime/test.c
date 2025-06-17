#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>

#define NUM_LAYERS 7
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define CHARACTER_WIDTH 128
#define CHARACTER_HEIGHT 128

typedef struct {
  SDL_Texture *texture;
  int speed;
  int offset;
} Layer;

void end_sdl(int ok, const char *msg, SDL_Window *window,
             SDL_Renderer *renderer) {
  if (!ok) {
    SDL_Log("%s: %s\n", msg, SDL_GetError());
  }
  if (renderer)
    SDL_DestroyRenderer(renderer);
  if (window)
    SDL_DestroyWindow(window);
  SDL_Quit();
  if (!ok)
    exit(EXIT_FAILURE);
}

void render_layer(SDL_Renderer *renderer, Layer *layer, int window_width,
                  int window_height) {
  int tex_width, tex_height;
  SDL_QueryTexture(layer->texture, NULL, NULL, &tex_width, &tex_height);

  float scale_x = (float)window_width / tex_width;
  float scale_y = (float)window_height / tex_height;
  float scale = scale_x < scale_y ? scale_x : scale_y;

  int display_width = tex_width * scale;
  int display_height = tex_height * scale;

  int x_offset = (window_width - display_width) / 2;
  int y_offset = (window_height - display_height) / 2;

  int offset = layer->offset % tex_width;

  SDL_Rect src1 = {offset, 0, tex_width - offset, tex_height};
  SDL_Rect dest1 = {x_offset, y_offset, (tex_width - offset) * scale,
                    display_height};

  SDL_Rect src2 = {0, 0, offset, tex_height};
  SDL_Rect dest2 = {x_offset + dest1.w, y_offset, offset * scale,
                    display_height};

  SDL_RenderCopy(renderer, layer->texture, &src1, &dest1);
  if (dest2.w > 0) {
    SDL_RenderCopy(renderer, layer->texture, &src2, &dest2);
  }
}

void game_loop(SDL_Window *window, SDL_Renderer *renderer, Layer layers[],
               SDL_Texture *character_texture) {
  SDL_Event event;
  SDL_bool running = SDL_TRUE;

  int char_x = WINDOW_WIDTH / 2 - CHARACTER_WIDTH / 2;
  int char_y = WINDOW_HEIGHT - CHARACTER_HEIGHT - 50;
  int character_frame = 0;
  int movement_speed = 5;

  while (running) {
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = SDL_FALSE;
      }
    }

    const Uint8 *state = SDL_GetKeyboardState(NULL);
    if (state[SDL_SCANCODE_RIGHT]) {
      char_x += movement_speed;
      for (int i = 0; i < NUM_LAYERS; i++) {
        layers[i].offset -= layers[i].speed;
      }
    }
    if (state[SDL_SCANCODE_LEFT]) {
      char_x -= movement_speed;
      for (int i = 0; i < NUM_LAYERS; i++) {
        layers[i].offset += layers[i].speed;
      }
    }

    SDL_RenderClear(renderer);

    for (int i = 0; i < NUM_LAYERS; i++) {
      render_layer(renderer, &layers[i], WINDOW_WIDTH, WINDOW_HEIGHT);
    }

    SDL_Rect src = {character_frame * CHARACTER_WIDTH, 0, CHARACTER_WIDTH,
                    CHARACTER_HEIGHT};
    SDL_Rect dest = {char_x, char_y, CHARACTER_WIDTH, CHARACTER_HEIGHT};
    SDL_RenderCopy(renderer, character_texture, &src, &dest);

    SDL_RenderPresent(renderer);

    character_frame = (character_frame + 1) % 8;

    SDL_Delay(1000 / 60);
  }
}

int main(int argc, char **argv) {
  SDL_Window *window = NULL;
  SDL_Renderer *renderer = NULL;

  if (SDL_Init(SDL_INIT_VIDEO) != 0)
    end_sdl(0, "Error initializing SDL", window, renderer);

  if (IMG_Init(IMG_INIT_PNG) != IMG_INIT_PNG)
    end_sdl(0, "Error initializing SDL_image", window, renderer);

  window = SDL_CreateWindow("Parallax with Moving Character",
                            SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                            WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
  if (!window)
    end_sdl(0, "Error creating window", window, renderer);

  renderer = SDL_CreateRenderer(
      window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
  if (!renderer)
    end_sdl(0, "Error creating renderer", window, renderer);

  Layer layers[NUM_LAYERS];
  char filepath[50];
  for (int i = 0; i < NUM_LAYERS; i++) {
    snprintf(filepath, sizeof(filepath), "bg/%d.png", i + 1);
    layers[i].texture = IMG_LoadTexture(renderer, filepath);
    if (!layers[i].texture)
      end_sdl(0, "Error loading background texture", window, renderer);
    layers[i].speed = i + 1; // Ajustez les vitesses ici
    layers[i].offset = 0;
  }

  SDL_Texture *character_texture = IMG_LoadTexture(renderer, "perso/Walk.png");
  if (!character_texture)
    end_sdl(0, "Error loading character texture", window, renderer);

  game_loop(window, renderer, layers, character_texture);

  for (int i = 0; i < NUM_LAYERS; i++) {
    SDL_DestroyTexture(layers[i].texture);
  }
  SDL_DestroyTexture(character_texture);

  end_sdl(1, "Normal exit", window, renderer);
  return 0;
}
