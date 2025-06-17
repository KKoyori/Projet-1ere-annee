#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdbool.h>

// Définition des constantes
#define SCREEN_WIDTH 550
#define SCREEN_HEIGHT 300
#define NUM_LAYERS 5

// Structure pour représenter une couche de parallaxe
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

// Initialiser les couches de parallaxe
void init_layers(Layer layers[], SDL_Renderer *renderer) {
  char bg_path[20];
  for (int i = 0; i < NUM_LAYERS; i++) {
    snprintf(bg_path, sizeof(bg_path), "bg/%d.png", i + 1);
    layers[i].texture = load_texture(bg_path, renderer);
    layers[i].speed =
        0.5f * (i + 1); // Augmenter la vitesse de 0.5 à chaque couche
    layers[i].offset = 0;
  }
}

// Mettre à jour les couches de parallaxe
void update_layers(Layer layers[], float direction) {
  for (int i = 0; i < NUM_LAYERS; i++) {
    layers[i].offset += direction * layers[i].speed;
    // Assurez-vous que le décalage reste dans les limites de la texture pour
    // éviter les coupures visibles
    int tex_width;
    SDL_QueryTexture(layers[i].texture, NULL, NULL, &tex_width, NULL);
    if (layers[i].offset >= tex_width)
      layers[i].offset -= tex_width;
    if (layers[i].offset <= -tex_width)
      layers[i].offset += tex_width;
  }
}

// Rendre les couches de parallaxe
void render_layers(Layer layers[], SDL_Renderer *renderer) {
  for (int i = 0; i < NUM_LAYERS; i++) {
    int tex_width, tex_height;
    SDL_QueryTexture(layers[i].texture, NULL, NULL, &tex_width, &tex_height);

    // Calculer le nombre de répétitions nécessaires pour couvrir l'écran
    int num_repeats = (SCREEN_WIDTH / tex_width) + 2;

    for (int j = -1; j <= num_repeats; j++) {
      SDL_Rect dest_rect = {(int)layers[i].offset + j * tex_width,
                            SCREEN_HEIGHT -
                                tex_height, // Positionner en bas de l'écran
                            tex_width, tex_height};
      SDL_RenderCopy(renderer, layers[i].texture, NULL, &dest_rect);
    }
  }
}

// Nettoyer les ressources des couches de parallaxe
void cleanup_layers(Layer layers[]) {
  for (int i = 0; i < NUM_LAYERS; i++) {
    SDL_DestroyTexture(layers[i].texture);
  }
}

int main(int argc, char *argv[]) {
  SDL_Init(SDL_INIT_VIDEO);
  IMG_Init(IMG_INIT_PNG);

  SDL_Window *window = SDL_CreateWindow("Parallax Demo", SDL_WINDOWPOS_CENTERED,
                                        SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH,
                                        SCREEN_HEIGHT, SDL_WINDOW_SHOWN);

  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  Layer layers[NUM_LAYERS];
  init_layers(layers, renderer);

  bool running = true;
  while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = false;
      }
    }

    const Uint8 *keystates = SDL_GetKeyboardState(NULL);
    float direction = 0;
    if (keystates[SDL_SCANCODE_LEFT]) {
      direction = 1;
    } else if (keystates[SDL_SCANCODE_RIGHT]) {
      direction = -1;
    }

    update_layers(layers, direction);

    SDL_RenderClear(renderer);
    render_layers(layers, renderer);
    SDL_RenderPresent(renderer);
    SDL_Delay(10);
  }

  cleanup_layers(layers);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  IMG_Quit();
  SDL_Quit();

  return 0;
}
