#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdbool.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define PLAYER_SPEED 5

#define FRAME_WIDTH 128
#define FRAME_HEIGHT 128

#define IDLE_FRAME_COUNT 6
#define WALK_FRAME_COUNT 12

int main(int argc, char *argv[]) {
  SDL_Init(SDL_INIT_VIDEO);
  IMG_Init(IMG_INIT_PNG);

  SDL_Window *window = SDL_CreateWindow(
      "Idle & Walk Animation", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
      SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  SDL_Texture *playerIdleTexture =
      IMG_LoadTexture(renderer, "./animations/Idle.png");
  SDL_Texture *playerWalkTexture =
      IMG_LoadTexture(renderer, "./animations/Walk.png");

  SDL_Rect playerRect = {SCREEN_WIDTH / 2 - FRAME_WIDTH / 2,
                         SCREEN_HEIGHT - FRAME_HEIGHT - 32, FRAME_WIDTH,
                         FRAME_HEIGHT};

  SDL_Rect srcRect = {0, 0, FRAME_WIDTH, FRAME_HEIGHT};

  int currentFrame = 0;
  int frameTimer = 0;

  int velocityX = 0;

  bool running = true;
  SDL_Event event;

  while (running) {
    // Gestion des événements pour la fermeture ou ESC
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = false;
      } else if (event.type == SDL_KEYDOWN &&
                 event.key.keysym.sym == SDLK_ESCAPE) {
        running = false;
      }
    }

    // Récupérer l'état du clavier
    const Uint8 *keystates = SDL_GetKeyboardState(NULL);

    // Déplacement horizontal selon touches appuyées
    if (keystates[SDL_SCANCODE_RIGHT]) {
      velocityX = PLAYER_SPEED;
    } else if (keystates[SDL_SCANCODE_LEFT]) {
      velocityX = -PLAYER_SPEED;
    } else {
      velocityX = 0;
    }

    // Mise à jour position joueur
    playerRect.x += velocityX;

    // Limites de l'écran
    if (playerRect.x < 0)
      playerRect.x = 0;
    if (playerRect.x > SCREEN_WIDTH - playerRect.w)
      playerRect.x = SCREEN_WIDTH - playerRect.w;

    // Choix de la texture selon déplacement
    SDL_Texture *currentTexture;
    int frameCount;
    if (velocityX != 0) {
      currentTexture = playerWalkTexture;
      frameCount = WALK_FRAME_COUNT;
    } else {
      currentTexture = playerIdleTexture;
      frameCount = IDLE_FRAME_COUNT;
    }

    // Animation
    frameTimer++;
    if (frameTimer >= 5) { // Ajuste la vitesse de l’animation ici
      currentFrame = (currentFrame + 1) % frameCount;
      frameTimer = 0;
    }

    srcRect.w = FRAME_WIDTH;
    srcRect.h = FRAME_HEIGHT;
    srcRect.x = currentFrame * FRAME_WIDTH;

    SDL_RenderClear(renderer);
    SDL_RendererFlip flip = SDL_FLIP_NONE;
    if (velocityX < 0)
      flip = SDL_FLIP_HORIZONTAL;

    SDL_RenderCopyEx(renderer, currentTexture, &srcRect, &playerRect, 0, NULL,
                     flip);

    SDL_RenderPresent(renderer);

    SDL_Delay(16);
  }

  SDL_DestroyTexture(playerIdleTexture);
  SDL_DestroyTexture(playerWalkTexture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);

  IMG_Quit();
  SDL_Quit();

  return 0;
}
