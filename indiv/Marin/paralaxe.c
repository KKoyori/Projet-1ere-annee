#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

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

int main(int argc, char *argv[]) {
  bool textMode = false;
  for (int i = 1; i < argc; ++i) {
    if (strcmp(argv[i], "--text") == 0) {
      textMode = true;
      break;
    }
  }

  if (textMode) {
    printf("Mode textuel activé\n");

    Player player = {.rect = {0, 0, FRAME_WIDTH, FRAME_HEIGHT},
                     .velocityX = 0,
                     .currentFrame = 0,
                     .frameTimer = 0,
                     .state = STATE_IDLE,
                     .flip = SDL_FLIP_NONE,
                     .isShooting = false};

    char input;
    bool running = true;
    printf("Commandes : [g]auche, [d]roite, [s]hoot, [m]ourir, [q]uitter\n");

    while (running) {
      printf("\nÉtat: %s | Position X: %d | Frame: %d\n",
             player.state == STATE_IDLE    ? "IDLE"
             : player.state == STATE_WALK  ? "WALK"
             : player.state == STATE_SHOOT ? "SHOOT"
             : player.state == STATE_DEATH ? "DEATH"
                                           : "UNKNOWN",
             player.rect.x, player.currentFrame);

      printf("Entrée: ");
      scanf(" %c", &input);

      switch (input) {
      case 'g':
        player.velocityX = -PLAYER_SPEED;
        player.rect.x += player.velocityX;
        player.state = STATE_WALK;
        break;
      case 'd':
        player.velocityX = PLAYER_SPEED;
        player.rect.x += player.velocityX;
        player.state = STATE_WALK;
        break;
      case 's':
        player.state = STATE_SHOOT;
        player.isShooting = true;
        break;
      case 'm':
        player.state = STATE_DEATH;
        break;
      case 'q':
        running = false;
        continue;
      default:
        player.state = STATE_IDLE;
        break;
      }

      player.currentFrame++;
      if (player.currentFrame >= getFrameCount(player.state)) {
        if (player.state == STATE_SHOOT) {
          player.state = STATE_IDLE;
          player.isShooting = false;
        } else if (player.state == STATE_DEATH) {
          printf("Game Over. Fermeture dans 3 secondes...\n");
          SDL_Delay(3000);
          running = false;
        }
        player.currentFrame = 0;
      }
    }

    return 0;
  }

  // ----- MODE SDL GRAPHIQUE CI-DESSOUS -----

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
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
    return 1;
  }

  SDL_Texture *bgLayers[6];
  bgLayers[0] = IMG_LoadTexture(renderer, "./background/layer1.png");
  bgLayers[1] = IMG_LoadTexture(renderer, "./background/layer2.png");
  bgLayers[2] = IMG_LoadTexture(renderer, "./background/layer3.png");
  bgLayers[3] = IMG_LoadTexture(renderer, "./background/layer4.png");
  bgLayers[4] = IMG_LoadTexture(renderer, "./background/layer5.png");
  bgLayers[5] = IMG_LoadTexture(renderer, "./background/layer6.png");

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

    const Uint8 *keystates = SDL_GetKeyboardState(NULL);
    player.velocityX = 0;
    if (!player.isShooting) {
      if (keystates[SDL_SCANCODE_LEFT]) {
        player.velocityX = -PLAYER_SPEED;
        if (player.state != STATE_DEATH)
          player.flip = SDL_FLIP_HORIZONTAL;
      } else if (keystates[SDL_SCANCODE_RIGHT]) {
        player.velocityX = PLAYER_SPEED;
        if (player.state != STATE_DEATH)
          player.flip = SDL_FLIP_NONE;
      }
    }

    float parallaxFactors[6] = {0.15f, 0.3f, 0.525f, 0.75f, 1.05f, 1.35f};
    int bgWidth = 576;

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
        player.state = (player.velocityX != 0) ? STATE_WALK : STATE_IDLE;
      }
    }

    if (player.state != STATE_DEATH) {
      player.rect.x += player.velocityX;
      if (player.rect.x < 0)
        player.rect.x = 0;
      if (player.rect.x > SCREEN_WIDTH - FRAME_WIDTH)
        player.rect.x = SCREEN_WIDTH - FRAME_WIDTH;
    }

    player.frameTimer++;
    if (player.frameTimer >= 5) {
      player.currentFrame++;
      player.frameTimer = 0;

      if (player.currentFrame >= getFrameCount(player.state)) {
        if (player.state == STATE_DEATH) {
          player.currentFrame = getFrameCount(STATE_DEATH) - 1;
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
    for (int i = 0; i < 6; ++i) {
      SDL_Rect dst1 = {(int)bgOffsets[i], 0, bgWidth, SCREEN_HEIGHT};
      SDL_Rect dst2 = {(int)bgOffsets[i] + bgWidth, 0, bgWidth, SCREEN_HEIGHT};

      SDL_RenderCopy(renderer, bgLayers[i], NULL, &dst1);
      SDL_RenderCopy(renderer, bgLayers[i], NULL, &dst2);
    }

    SDL_Texture *currentTexture = getTextureForState(
        player.state, idleTexture, walkTexture, shootTexture, deathTexture);
    SDL_RenderCopyEx(renderer, currentTexture, &srcRect, &player.rect, 0, NULL,
                     player.flip);

    if (deathTriggered) {
      SDL_Color white = {255, 255, 255, 255};
      SDL_Surface *surface = TTF_RenderText_Blended(font, "GAME OVER", white);
      if (surface) {
        SDL_Texture *textTexture =
            SDL_CreateTextureFromSurface(renderer, surface);
        if (textTexture) {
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
