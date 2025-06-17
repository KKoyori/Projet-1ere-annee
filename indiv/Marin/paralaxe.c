#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdbool.h>

#define SCREEN_WIDTH 576
#define SCREEN_HEIGHT 324
#define PLAYER_SPEED 2

#define FRAME_WIDTH 128
#define FRAME_HEIGHT 128

#define IDLE_FRAME_COUNT 6
#define WALK_FRAME_COUNT 12
#define SHOOT_FRAME_COUNT 4
#define DEATH_FRAME_COUNT 5

typedef enum { STATE_IDLE, STATE_WALK, STATE_SHOOT, STATE_DEATH } PlayerState;

typedef struct {
  SDL_Rect rect;
  int velocityX;
  int currentFrame;
  int frameTimer;
  PlayerState state;
  SDL_RendererFlip flip;
  bool isShooting;
} Player;

int getFrameCount(PlayerState state) {
  switch (state) {
  case STATE_IDLE:
    return IDLE_FRAME_COUNT;
  case STATE_WALK:
    return WALK_FRAME_COUNT;
  case STATE_SHOOT:
    return SHOOT_FRAME_COUNT;
  case STATE_DEATH:
    return DEATH_FRAME_COUNT;
  default:
    return IDLE_FRAME_COUNT;
  }
}

SDL_Texture *getTextureForState(PlayerState state, SDL_Texture *idle,
                                SDL_Texture *walk, SDL_Texture *shoot,
                                SDL_Texture *death) {

  switch (state) {
  case STATE_IDLE:
    return idle;
  case STATE_WALK:
    return walk;
  case STATE_SHOOT:
    return shoot;
  case STATE_DEATH:
    return death;
  default:
    return idle;
  }
}

float wrapOffset(float offset, int width) {
  while (offset < -width)
    offset += width;
  while (offset >= 0)
    offset -= width;
  return offset;
}

int main() {
  printf("-- Contrôles ---\n");
  printf("Flèches gauche/droite : Déplacer le personnage\n");
  printf("Espace : Tirer\n");
  printf("D : Mourir (déclenche l'animation de mort)\n");
  printf("Échap : Quitter le jeu\n");

  SDL_Init(SDL_INIT_VIDEO);
  IMG_Init(IMG_INIT_PNG);

  if (TTF_Init() == -1) {
    fprintf(stderr, "Erreur SDL_ttf : %s\n", TTF_GetError());
    return 1;
  }

  SDL_Window *window = SDL_CreateWindow(
      "Idle, Walk & Shoot Animation", SDL_WINDOWPOS_CENTERED,
      SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  SDL_Texture *idleTexture = IMG_LoadTexture(renderer, "./animations/Idle.png");
  SDL_Texture *walkTexture = IMG_LoadTexture(renderer, "./animations/Walk.png");
  SDL_Texture *shootTexture =
      IMG_LoadTexture(renderer, "./animations/Aimed_shot.png");
  SDL_Texture *deathTexture =
      IMG_LoadTexture(renderer, "./animations/Death.png");

  TTF_Font *font = TTF_OpenFont("KRUNCH.ttf", 64);
  if (!font) {
    fprintf(stderr, "Erreur chargement police : %s\n", TTF_GetError());
    // Nettoyage SDL avant sortie
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
    return 1;
  }

  SDL_Texture *bgLayers[6];
  bgLayers[0] =
      IMG_LoadTexture(renderer, "./background/layer1.png"); // le plus éloigné
  bgLayers[1] = IMG_LoadTexture(renderer, "./background/layer2.png");
  bgLayers[2] = IMG_LoadTexture(renderer, "./background/layer3.png");
  bgLayers[3] = IMG_LoadTexture(renderer, "./background/layer4.png");
  bgLayers[4] = IMG_LoadTexture(renderer, "./background/layer5.png");
  bgLayers[5] =
      IMG_LoadTexture(renderer, "./background/layer6.png"); // le plus proche

  float bgOffsets[6] = {0};

  Player player = {.rect = {SCREEN_WIDTH / 2 - FRAME_WIDTH / 2,
                            SCREEN_HEIGHT - FRAME_HEIGHT, FRAME_WIDTH,
                            FRAME_HEIGHT},
                   .velocityX = 0,
                   .currentFrame = 0,
                   .frameTimer = 0,
                   .state = STATE_IDLE,
                   .flip = SDL_FLIP_NONE,
                   .isShooting = false};

  SDL_Rect srcRect = {0, 0, FRAME_WIDTH, FRAME_HEIGHT};

  bool running = true;
  SDL_Event event;

  bool deathTriggered = false;
  Uint32 deathStartTime = 0;

  while (running) {
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT ||
          (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE)) {
        running = false;
      }
      if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_d) {
        // Déclenchement de l'état de mort
        if (!deathTriggered) {
          player.state = STATE_DEATH;
          player.isShooting = false;
          player.currentFrame = 0;
          player.frameTimer = 0;
          deathTriggered = true;
          deathStartTime = SDL_GetTicks();
        }
      }
    }

    // Entrées clavier
    const Uint8 *keystates = SDL_GetKeyboardState(NULL);

    // Mouvement
    player.velocityX = 0;
    if (!player.isShooting) {
      if (keystates[SDL_SCANCODE_LEFT]) {
        player.velocityX = -PLAYER_SPEED;
        if (player.state != STATE_DEATH) {
          player.flip = SDL_FLIP_HORIZONTAL;
        }
      } else if (keystates[SDL_SCANCODE_RIGHT]) {

        player.velocityX = PLAYER_SPEED;
        if (player.state != STATE_DEATH) {

          player.flip = SDL_FLIP_NONE;
        }
      }
    }

    float parallaxFactors[6] = {0.15f, 0.3f, 0.525f, 0.75f, 1.05f, 1.35f};

    int bgWidth = 576; // largeur des images de fond

    if (player.state != STATE_DEATH) {
      for (int i = 0; i < 6; ++i) {
        bgOffsets[i] -= player.velocityX * parallaxFactors[i];
        bgOffsets[i] = wrapOffset(bgOffsets[i], bgWidth);
      }
    }

    if (!deathTriggered) {
      if (keystates[SDL_SCANCODE_SPACE] && !player.isShooting) {
        player.state = STATE_SHOOT;
        player.isShooting = true;
        player.currentFrame = 0;
        player.frameTimer = 0;
      } else if (!player.isShooting) {
        if (player.velocityX != 0) {
          player.state = STATE_WALK;
        } else {
          player.state = STATE_IDLE;
        }
      }
    }
    // Sinon on reste en STATE_DEATH, donc ne rien faire pour changer state

    // Mise à jour position joueur

    if (player.state != STATE_DEATH) {

      player.rect.x += player.velocityX;
      if (player.rect.x < 0)
        player.rect.x = 0;
      if (player.rect.x > SCREEN_WIDTH - FRAME_WIDTH)
        player.rect.x = SCREEN_WIDTH - FRAME_WIDTH;
    }

    // Animation
    player.frameTimer++;
    if (player.frameTimer >= 5) {
      player.currentFrame++;
      player.frameTimer = 0;

      if (player.currentFrame >= getFrameCount(player.state)) {
        if (player.state == STATE_DEATH) {
          player.currentFrame = getFrameCount(STATE_DEATH) -
                                1; // Bloque sur la dernière frame de mort
        } else if (player.isShooting) {
          player.isShooting = false;
          player.state = (player.velocityX != 0) ? STATE_WALK : STATE_IDLE;
          player.currentFrame = 0;
        } else {
          player.currentFrame = 0;
        }
      }
    }

    srcRect.x = player.currentFrame * FRAME_WIDTH;
    srcRect.y = 0;
    srcRect.w = FRAME_WIDTH;
    srcRect.h = FRAME_HEIGHT;

    SDL_RenderClear(renderer);

    // Dessiner les 6 couches de background avec parallaxe
    for (int i = 0; i < 6; ++i) {
      SDL_Rect dst1 = {(int)bgOffsets[i], 0, bgWidth, SCREEN_HEIGHT};
      SDL_Rect dst2 = {(int)bgOffsets[i] + bgWidth, 0, bgWidth, SCREEN_HEIGHT};

      SDL_RenderCopy(renderer, bgLayers[i], NULL, &dst1);
      SDL_RenderCopy(renderer, bgLayers[i], NULL, &dst2);
    }

    // Ensuite, dessin du joueur
    SDL_Texture *currentTexture = getTextureForState(
        player.state, idleTexture, walkTexture, shootTexture, deathTexture);
    SDL_RenderCopyEx(renderer, currentTexture, &srcRect, &player.rect, 0, NULL,
                     player.flip);

    // Si on est mort, on attend 3 secondes avant de quitter
    if (deathTriggered) {
      SDL_Color white = {255, 255, 255, 255};
      SDL_Surface *surface = TTF_RenderText_Blended(font, "GAME OVER", white);
      if (!surface) {
        fprintf(stderr, "Erreur TTF_RenderText_Blended: %s\n", TTF_GetError());
      } else {
        SDL_Texture *textTexture =
            SDL_CreateTextureFromSurface(renderer, surface);
        if (!textTexture) {
          fprintf(stderr, "Erreur SDL_CreateTextureFromSurface: %s\n",
                  SDL_GetError());
        } else {
          SDL_Rect textRect;
          textRect.w = surface->w;
          textRect.h = surface->h;
          textRect.x = (SCREEN_WIDTH - textRect.w) / 2;
          textRect.y = (SCREEN_HEIGHT - textRect.h) / 2;

          SDL_RenderCopy(renderer, textTexture, NULL, &textRect);

          SDL_DestroyTexture(textTexture);
        }
        SDL_FreeSurface(surface);
      }
    }
    SDL_RenderPresent(renderer);
    if (deathTriggered && SDL_GetTicks() - deathStartTime >= 3000) {
      running = false;
    }

    SDL_Delay(16);
  }

  SDL_DestroyTexture(idleTexture);
  SDL_DestroyTexture(walkTexture);
  SDL_DestroyTexture(shootTexture);
  SDL_DestroyTexture(deathTexture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  IMG_Quit();
  SDL_Quit();

  return 0;
}
