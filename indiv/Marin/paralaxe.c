#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdbool.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define PLAYER_SPEED 5

#define IDLE_FRAME_WIDTH 128
#define IDLE_FRAME_HEIGHT 128
#define IDLE_FRAME_COUNT 6

#define WALK_FRAME_COUNT 12

typedef struct {
  SDL_Texture *texture;
  int width, height;
  float x;
  float scrollSpeed;
} BackgroundLayer;

SDL_Texture *loadTexture(const char *path, SDL_Renderer *renderer) {
  SDL_Surface *surface = IMG_Load(path);
  if (!surface) {
    SDL_Log("Failed to load image %s: %s", path, IMG_GetError());
    return NULL;
  }
  SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
  SDL_FreeSurface(surface);
  return texture;
}

void renderBackgroundLayer(BackgroundLayer *layer, SDL_Renderer *renderer) {
  int x1 = ((int)(layer->x) % layer->width + layer->width) % layer->width;
  int x2 = x1 - layer->width;

  SDL_Rect src = {0, 0, layer->width, layer->height};
  SDL_Rect dst1 = {x1, 0, layer->width, layer->height};
  SDL_Rect dst2 = {x2, 0, layer->width, layer->height};

  SDL_RenderCopy(renderer, layer->texture, &src, &dst1);
  SDL_RenderCopy(renderer, layer->texture, &src, &dst2);
}

int main(int argc, char *argv[]) {
  SDL_Init(SDL_INIT_VIDEO);
  IMG_Init(IMG_INIT_PNG);

  SDL_Window *window = SDL_CreateWindow(
      "Animation avec Parallax", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
      SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  // Charger les couches de fond
  BackgroundLayer layers[3] = {
      {loadTexture("layer1.png", renderer), SCREEN_WIDTH, SCREEN_HEIGHT, 0,
       0.2f},
      {loadTexture("layer2.png", renderer), SCREEN_WIDTH, SCREEN_HEIGHT, 0,
       0.5f},
      {loadTexture("Red_Eclipse.png", renderer), SCREEN_WIDTH, SCREEN_HEIGHT, 0,
       1.0f},
  };

  // Charger sprite joueur
  SDL_Texture *playerTexture = loadTexture("./animations/Idle.png", renderer);
  SDL_Rect playerRect = {SCREEN_WIDTH / 2 - IDLE_FRAME_WIDTH / 2,
                         SCREEN_HEIGHT - IDLE_FRAME_HEIGHT - 32,
                         IDLE_FRAME_WIDTH, IDLE_FRAME_HEIGHT};

  int currentFrame = 0;
  int frameTimer = 0;

  SDL_Rect srcRect = {0, 0, 128, 128}; // source depuis la sprite sheet

  bool running = true;
  SDL_Event event;
  int velocityX = 0;
  int velocityY = 0;

  int currentCharacter = 0; // 0, 1, etc.
  int startRow = currentCharacter * 4;

  int direction = 0; // 0: bas, 1: gauche, 2: droite, 3: haut

  while (running) {
    // Gestion des événements
    while (SDL_PollEvent(&event)) {

      switch (event.type) {
      case SDL_QUIT:
        running = false;
        break;
      case SDL_KEYDOWN:
        switch (event.key.keysym.sym) {
        case SDLK_ESCAPE:
          running = false;
          break;
        case SDLK_RIGHT:
          velocityX = PLAYER_SPEED;
          direction = 2;
          break;
        case SDLK_LEFT:
          velocityX = -PLAYER_SPEED;
          direction = 1;
          break;
        case SDLK_DOWN:
          velocityY = PLAYER_SPEED;
          direction = 0;
          break;
        case SDLK_UP:
          velocityY = -PLAYER_SPEED;
          direction = 3;
          break;

        default:
          break;
        }
        break;
      case SDL_KEYUP:
        if (event.key.keysym.sym == SDLK_RIGHT ||
            event.key.keysym.sym == SDLK_LEFT)
          velocityX = 0;
        if (event.key.keysym.sym == SDLK_UP ||
            event.key.keysym.sym == SDLK_DOWN)
          velocityY = 0;
        break;
      }
    }

    // Mise à jour position joueur
    playerRect.x += velocityX;
    playerRect.y += velocityY;

    // Si le joueur se déplace, animer
    if (velocityX != 0 || velocityY != 0) {
      frameTimer++;
      if (frameTimer >= 10) {
        currentFrame = (currentFrame + 1) % WALK_FRAME_COUNT;
        frameTimer = 0;
      }
    }
    srcRect.x = currentFrame * 64;
    srcRect.y = (startRow + direction) * 64;

    if (velocityX == 0 && velocityY == 0) {
      frameTimer++;
      if (frameTimer >= 10) {
        currentFrame = (currentFrame + 1) % IDLE_FRAME_COUNT;
        frameTimer = 0;
      }
      srcRect.x = currentFrame * IDLE_FRAME_WIDTH;
      srcRect.y = 0;
    }

    if (playerRect.x < 0)
      playerRect.x = 0;
    if (playerRect.x > SCREEN_WIDTH - playerRect.w)
      playerRect.x = SCREEN_WIDTH - playerRect.w;

    if (playerRect.y < 0)
      playerRect.y = 0;
    if (playerRect.y > SCREEN_HEIGHT - playerRect.h)
      playerRect.y = SCREEN_HEIGHT - playerRect.h;

    // Mise à jour des couches
    for (int i = 0; i < 3; i++) {
      layers[i].x -= layers[i].scrollSpeed * velocityX;
    }

    // Rendu
    SDL_RenderClear(renderer);

    for (int i = 0; i < 3; i++)
      renderBackgroundLayer(&layers[i], renderer);

    SDL_RenderCopy(renderer, playerTexture, &srcRect, &playerRect);

    SDL_RenderPresent(renderer);
    SDL_Delay(16);
  }

  // Nettoyage
  for (int i = 0; i < 3; i++)
    SDL_DestroyTexture(layers[i].texture);
  SDL_DestroyTexture(playerTexture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  IMG_Quit();
  SDL_Quit();

  return 0;
}
