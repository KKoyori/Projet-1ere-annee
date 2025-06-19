#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SCREEN_WIDTH 576
#define SCREEN_HEIGHT 324
#define PLAYER_SPEED 2

#define FRAME_WIDTH 128
#define FRAME_HEIGHT 128

#define IDLE_NB_FRAME 6
#define WALK_NB_FRAME 12
#define SHOOT_NB_FRAME 4
#define DEATH_NB_FRAME 5

typedef enum { ETAT_IDLE, ETAT_WALK, ETAT_SHOOT, ETAT_DEATH } PlayerState;

typedef struct Joueur {
  SDL_Rect rect;          // Rectangle de position et taille du joueur
  int vitesseX;           // Vitesse horizontale du joueur
  int frameEnCours;       // Indice de la frame actuelle
  int frameTimer;         // Compteur pour le changement de frame
  PlayerState etat;       // État actuel du joueur
  SDL_RendererFlip flip;  // Orientation du sprite (normal ou inversé)
  bool estEnTrainDeTirer; // Indique si le joueur est en train de tirer
} Joueur;

int getNbFrame(PlayerState etat) { // Retourne le nombre de frames pour l'état
  switch (etat) {
  case ETAT_IDLE:
    return IDLE_NB_FRAME;
  case ETAT_WALK:
    return WALK_NB_FRAME;
  case ETAT_SHOOT:
    return SHOOT_NB_FRAME;
  case ETAT_DEATH:
    return DEATH_NB_FRAME;
  default:
    return IDLE_NB_FRAME;
  }
}

SDL_Texture *getTexturePourEtat(PlayerState etat, SDL_Texture *idle,
                                SDL_Texture *walk, SDL_Texture *shoot,
                                SDL_Texture *death) {
  switch (etat) {
  case ETAT_IDLE:
    return idle;
  case ETAT_WALK:
    return walk;
  case ETAT_SHOOT:
    return shoot;
  case ETAT_DEATH:
    return death;
  default:
    return idle;
  }
}

float wrapOffset(float offset,
                 int width) { // pour gérer la boucle infinie du background
  while (offset < -width)
    offset += width;
  while (offset >= 0)
    offset -= width;
  return offset;
}

// -- Version texte simplifiée --
void jeu_texte() {
#define LINE_LENGTH 25
#define BUILDING_HEIGHT 5

  int position = LINE_LENGTH / 2; // position initiale au centre
  char input;
  int attack = 0;

  // Générer des hauteurs aléatoires pour chaque immeuble
  int buildings[LINE_LENGTH];
  srand(time(NULL));
  for (int i = 0; i < LINE_LENGTH; i++) {
    buildings[i] = 1 + rand() % BUILDING_HEIGHT; // entre 1 et 5
  }

  printf("Déplace le 'A' avec q (gauche) et d (droite), attaque avec e. Tape x "
         "pour "
         "quitter/mourir.\n");

  while (1) {
    for (int h = BUILDING_HEIGHT; h > 0; h--) {
      for (int i = 0; i < LINE_LENGTH; i++) {
        if (buildings[i] >= h) {
          printf("|#|");
        } else {
          printf("   ");
        }
      }
      printf("\n");
    }

    // Joueur
    for (int i = 0; i < LINE_LENGTH; i++) {
      if (i == position)
        printf(" A ");
      else
        printf("---");
    }
    printf("\n");
    if (attack == 1) {
      printf("Attaque !\n");
      attack = 0;
    }
    input = getchar();
    while (getchar() != '\n')
      ; // vider le buffer

    if (input == 'q') {
      if (position > 0)
        position--;
    } else if (input == 'd') {
      if (position < LINE_LENGTH - 1)
        position++;
    } else if (input == 'e') {
      printf("\nAttaque !\n");
    } else if (input == 'x') {
      break;
    }
  }
  printf("\nFin du jeu texte.\n");
}

// --- Version SDL complète ---
int jeu_sdl() {
  printf("-- Contrôles ---\n");
  printf("Flèches gauche/droite : Déplacer le personnage\n");
  printf("Espace : Tirer\n");
  printf("D : Mourir (déclenche l'animation de mort)\n");
  printf("Échap : Quitter le jeu\n");

  if (SDL_Init(SDL_INIT_VIDEO) != 0) {
    fprintf(stderr, "Erreur SDL_Init : %s\n", SDL_GetError());
    return 1;
  }
  if (IMG_Init(IMG_INIT_PNG) == 0) {
    fprintf(stderr, "Erreur IMG_Init : %s\n", IMG_GetError());
    SDL_Quit();
    return 1;
  }

  if (TTF_Init() == -1) {
    fprintf(stderr, "Erreur SDL_ttf : %s\n", TTF_GetError());
    IMG_Quit();
    SDL_Quit();
    return 1;
  }

  SDL_Window *window = SDL_CreateWindow(
      "Idle, Walk & Shoot Animation", SDL_WINDOWPOS_CENTERED,
      SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
  if (!window) {
    fprintf(stderr, "Erreur SDL_CreateWindow : %s\n", SDL_GetError());
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
    return 1;
  }
  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
  if (!renderer) {
    fprintf(stderr, "Erreur SDL_CreateRenderer : %s\n", SDL_GetError());
    SDL_DestroyWindow(window);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
    return 1;
  }

  SDL_Texture *idleTexture = IMG_LoadTexture(renderer, "./animations/Idle.png");
  SDL_Texture *walkTexture = IMG_LoadTexture(renderer, "./animations/Walk.png");
  SDL_Texture *shootTexture =
      IMG_LoadTexture(renderer, "./animations/Aimed_shot.png");
  SDL_Texture *deathTexture =
      IMG_LoadTexture(renderer, "./animations/Death.png");

  if (!idleTexture || !walkTexture || !shootTexture || !deathTexture) {
    fprintf(stderr, "Erreur chargement textures : %s\n", SDL_GetError());
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
    return 1;
  }

  TTF_Font *font = TTF_OpenFont("KRUNCH.ttf", 64);
  if (!font) {
    fprintf(stderr, "Erreur chargement police : %s\n", TTF_GetError());
    SDL_DestroyTexture(idleTexture);
    SDL_DestroyTexture(walkTexture);
    SDL_DestroyTexture(shootTexture);
    SDL_DestroyTexture(deathTexture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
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

  for (int i = 0; i < 6; ++i) {
    if (!bgLayers[i]) {
      fprintf(stderr, "Erreur chargement background layer %d : %s\n", i,
              SDL_GetError());
      for (int j = 0; j < i; ++j)
        SDL_DestroyTexture(bgLayers[j]);
      TTF_CloseFont(font);
      SDL_DestroyTexture(idleTexture);
      SDL_DestroyTexture(walkTexture);
      SDL_DestroyTexture(shootTexture);
      SDL_DestroyTexture(deathTexture);
      SDL_DestroyRenderer(renderer);
      SDL_DestroyWindow(window);
      TTF_Quit();
      IMG_Quit();
      SDL_Quit();
      return 1;
    }
  }

  float bgOffsets[6] = {0}; // Pour stocker les offsets des couches

  Joueur joueur = {.rect = {SCREEN_WIDTH / 2 - FRAME_WIDTH / 2,
                            SCREEN_HEIGHT - FRAME_HEIGHT, FRAME_WIDTH,
                            FRAME_HEIGHT},
                   .vitesseX = 0,
                   .frameEnCours = 0,
                   .frameTimer = 0,
                   .etat = ETAT_IDLE,
                   .flip = SDL_FLIP_NONE,
                   .estEnTrainDeTirer = false};

  SDL_Rect srcRect = {0, 0, FRAME_WIDTH,
                      FRAME_HEIGHT}; // Rectangle source pour la texture

  bool program_on = true;
  SDL_Event event;

  bool estMort = false;
  Uint32 debutTempsMort = 0;

  while (program_on) {
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT ||
          (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE)) {
        program_on = false;
      }
      if (event.type == SDL_KEYDOWN &&
          event.key.keysym.sym == SDLK_d) { // Touche D pour mourir
        if (!estMort) {
          joueur.etat = ETAT_DEATH;
          joueur.estEnTrainDeTirer = false;
          joueur.frameEnCours = 0;
          joueur.frameTimer = 0;
          estMort = true;
          debutTempsMort = SDL_GetTicks();
        }
      }
    }

    const Uint8 *keystates = SDL_GetKeyboardState(NULL);

    joueur.vitesseX = 0; //
    if (!joueur.estEnTrainDeTirer) {
      if (keystates[SDL_SCANCODE_LEFT]) {
        joueur.vitesseX = -PLAYER_SPEED;
        if (joueur.etat != ETAT_DEATH) {
          joueur.flip = SDL_FLIP_HORIZONTAL;
        }
      } else if (keystates[SDL_SCANCODE_RIGHT]) {
        joueur.vitesseX = PLAYER_SPEED;
        if (joueur.etat != ETAT_DEATH) {
          joueur.flip = SDL_FLIP_NONE;
        }
      }
    }

    float parallaxFactors[6] = {0.15, 0.3, 0.525, 0.75, 1.05, 1.35};

    if (joueur.etat != ETAT_DEATH) {
      for (int i = 0; i < 6; ++i) {
        bgOffsets[i] -= joueur.vitesseX * parallaxFactors[i];
        bgOffsets[i] =
            wrapOffset(bgOffsets[i], 576); // 576 est la largeur de l'écran
      }
    }

    if (!estMort) {
      if (keystates[SDL_SCANCODE_SPACE] && !joueur.estEnTrainDeTirer) {
        joueur.etat = ETAT_SHOOT;
        joueur.estEnTrainDeTirer = true;
        joueur.frameEnCours = 0;
        joueur.frameTimer = 0;
      } else if (!joueur.estEnTrainDeTirer) {
        if (joueur.vitesseX != 0) {
          joueur.etat = ETAT_WALK;
        } else {
          joueur.etat = ETAT_IDLE;
        }
      }
    }

    if (joueur.etat != ETAT_DEATH) {
      joueur.rect.x += joueur.vitesseX;
      if (joueur.rect.x < 0) // Pour éviter de sortir de l'écran (à gauche)
        joueur.rect.x = 0;
      if (joueur.rect.x > SCREEN_WIDTH - FRAME_WIDTH) // à droite
        joueur.rect.x = SCREEN_WIDTH - FRAME_WIDTH;
    }

    joueur.frameTimer++;
    if (joueur.frameTimer >= 5) { // Changement de frame toutes les 5 itérations
      joueur.frameEnCours++;      // On passe à la frame suivante
      joueur.frameTimer = 0;

      if (joueur.frameEnCours >=
          getNbFrame(joueur.etat)) {     // Si on a dépassé le nombre de frames
        if (joueur.etat == ETAT_DEATH) { // Si on meurt
          joueur.frameEnCours =
              getNbFrame(ETAT_DEATH) -
              1; // Dernière frame de mort (pour que le joueur reste mort)
        } else if (joueur.estEnTrainDeTirer) { // Si on tire
          joueur.estEnTrainDeTirer = false;
          joueur.etat = ETAT_IDLE; // On revient à l'état idle après le tir
          joueur.frameEnCours = 0;
        } else {
          joueur.frameEnCours = 0;
        }
      }
    }

    srcRect.x =
        joueur.frameEnCours * FRAME_WIDTH; // Pour savoir quelle frame afficher
    srcRect.y = 0; // Les frames sont sur une seule ligne
    srcRect.w = FRAME_WIDTH;
    srcRect.h = FRAME_HEIGHT;

    SDL_RenderClear(renderer); // On vide le renderer

    for (int i = 0; i < 6; ++i) { // Pour chaque couche de background
      SDL_Rect dst1 = {
          (int)bgOffsets[i], 0, SCREEN_WIDTH,
          SCREEN_HEIGHT}; // Position de la première partie du background
      SDL_Rect dst2 = {(int)bgOffsets[i] + SCREEN_WIDTH, 0, SCREEN_WIDTH,
                       SCREEN_HEIGHT}; // Position de la seconde partie du
                                       // background, décalée
      SDL_RenderCopy(renderer, bgLayers[i], NULL, &dst1);
      SDL_RenderCopy(renderer, bgLayers[i], NULL, &dst2);
    }

    SDL_Texture *currentTexture = getTexturePourEtat(
        joueur.etat, idleTexture, walkTexture, shootTexture, deathTexture);

    SDL_RenderCopyEx(renderer, currentTexture, &srcRect, &joueur.rect, 0, NULL,
                     joueur.flip);

    if (estMort) {
      Uint32 now = SDL_GetTicks();
      SDL_Color white = {255, 255, 255, 255};
      SDL_Surface *surface = TTF_RenderText_Blended(
          font, "GAME OVER", white); // On affiche "GAME OVER" en blanc
      if (!surface) {
        fprintf(stderr, "Erreur TTF_RenderText_Blended: %s\n", TTF_GetError());
      } else {
        SDL_Texture *textTexture = SDL_CreateTextureFromSurface(
            renderer, surface); // On transforme la surface en texture
        if (!textTexture) {
          fprintf(stderr, "Erreur SDL_CreateTextureFromSurface: %s\n",
                  SDL_GetError());
        } else {
          SDL_Rect textRect; // Rectangle pour mettre le texte
          textRect.w = surface->w;
          textRect.h = surface->h;
          textRect.x = (SCREEN_WIDTH - textRect.w) / 2; // au centre
          textRect.y = (SCREEN_HEIGHT - textRect.h) / 2;

          SDL_RenderCopy(renderer, textTexture, NULL, &textRect);

          SDL_DestroyTexture(textTexture);
        }
        SDL_FreeSurface(surface);
      }
      if (now - debutTempsMort >= 2000) { // Pour attendre 2s
        program_on = false;               // On arrête le jeu
      }
    }
    SDL_RenderPresent(renderer);

    SDL_Delay(16);
  }

  for (int i = 0; i < 6; ++i)
    SDL_DestroyTexture(bgLayers[i]);
  TTF_CloseFont(font);

  SDL_DestroyTexture(idleTexture);
  SDL_DestroyTexture(walkTexture);
  SDL_DestroyTexture(shootTexture);
  SDL_DestroyTexture(deathTexture);

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  TTF_Quit();
  IMG_Quit();
  SDL_Quit();

  return 0;
}

int main(int argc, char *argv[]) {
  if (argc > 1 && strcmp(argv[1], "--text") == 0) {
    jeu_texte();
  } else {
    return jeu_sdl();
  }
  return 0;
}
