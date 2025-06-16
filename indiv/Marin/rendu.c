#include <SDL2/SDL.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

void end_sdl(char ok,                  // fin normale : ok = 0 ; anormale ok = 1
             char const *msg,          // message à afficher
             SDL_Window *window,       // fenêtre à fermer
             SDL_Renderer *renderer) { // renderer à fermer
  char msg_formated[255];
  int l;

  if (!ok) { // Affichage de ce qui ne va pas
    strncpy(msg_formated, msg, 250);
    l = strlen(msg_formated);
    strcpy(msg_formated + l, " : %s\n");

    SDL_Log(msg_formated, SDL_GetError());
  }

  if (renderer != NULL) { // Destruction si nécessaire du renderer
    SDL_DestroyRenderer(
        renderer); // Attention : on suppose que les NULL sont maintenus !!
    renderer = NULL;
  }
  if (window != NULL) { // Destruction si nécessaire de la fenêtre
    SDL_DestroyWindow(
        window); // Attention : on suppose que les NULL sont maintenus !!
    window = NULL;
  }

  SDL_Quit();

  if (!ok) { // On quitte si cela ne va pas
    exit(EXIT_FAILURE);
  }
}

SDL_bool program_on = SDL_TRUE, event_utile = SDL_FALSE;
SDL_Event event;

void drawBall(SDL_Renderer *renderer, int x, int y, int radius, int r, int g,
              int b, int h) {
  // Dessine un cercle plein
  SDL_SetRenderDrawColor(renderer, r, g, b, h); // Couleur rouge
  for (int w = 0; w < radius * 2; w++) {
    for (int h = 0; h < radius * 2; h++) {
      int dx = radius - w; // Distance horizontale du centre
      int dy = radius - h; // Distance verticale du centre
      if ((dx * dx + dy * dy) <= (radius * radius)) {
        SDL_RenderDrawPoint(renderer, x + dx, y + dy);
      }
    }
  }
}

int main(int argc, char **argv) {
  (void)argc;
  (void)argv;

  SDL_Window *window = NULL;
  SDL_Renderer *renderer = NULL;
  SDL_DisplayMode screen;

  if (SDL_Init(SDL_INIT_VIDEO) != 0)
    end_sdl(0, "ERROR SDL INIT", window, renderer);

  SDL_GetCurrentDisplayMode(0, &screen);

  window = SDL_CreateWindow("Premier dessin", SDL_WINDOWPOS_CENTERED,
                            SDL_WINDOWPOS_CENTERED, screen.w * 0.66,
                            screen.h * 0.66, SDL_WINDOW_SHOWN);
  if (window == NULL)
    end_sdl(0, "ERROR WINDOW CREATION", window, renderer);

  renderer = SDL_CreateRenderer(
      window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
  if (renderer == NULL)
    end_sdl(0, "ERROR RENDERER CREATION", window, renderer);

  SDL_bool program_on = SDL_TRUE;
  SDL_Event event;

  SDL_bool touche_d_deja_traitee = SDL_FALSE;
  SDL_bool debug = SDL_FALSE;

  while (program_on) {
    // Gérer les événements
    while (SDL_PollEvent(&event)) {
      switch (event.type) {
      case SDL_QUIT:
        program_on = SDL_FALSE;
        break;

      case SDL_KEYDOWN:
        switch (event.key.keysym.sym) {
        case SDLK_ESCAPE:
          program_on = SDL_FALSE;
          break;

        case SDLK_o:
          SDL_SetWindowSize(window, screen.w * 0.75, screen.h * 0.75);
          break;

        case SDLK_i:
          SDL_SetWindowSize(window, screen.w * 0.5, screen.h * 0.5);
          break;

        case SDLK_d:
          if (!touche_d_deja_traitee) {
            touche_d_deja_traitee = SDL_TRUE;
            if (debug) {
              SDL_Log("Debug mode désactivé");
              debug = SDL_FALSE;
            } else {
              SDL_Log("Debug mode activé");
              debug = SDL_TRUE;
            }
          }
          event_utile = SDL_TRUE;
          break;

        case SDL_KEYUP: // Le type de event est : une touche relâchée
          if (event.key.keysym.sym == SDLK_d) {
            touche_d_deja_traitee = SDL_FALSE;
          }
          event_utile = SDL_TRUE;
          break;

        default:
          break;
        }
        break;
      default:
        break;
      }
    }
    int largeurFenetre, hauteurFenetre;
    SDL_GetWindowSize(window, &largeurFenetre, &hauteurFenetre);
    int xBalle = largeurFenetre / 2;
    int yBalle = hauteurFenetre / 2;
    if (debug) {
      printf("Position de la balle : %d, %d\n", xBalle, yBalle);
    }

    int radius = 50;
    int r = 255, g = 255, b = 0, h = 255; // Couleur rouge

    // Mise à jour graphique
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // noir
    SDL_RenderClear(renderer);

    drawBall(renderer, xBalle, yBalle, radius, r, g, b, h);

    SDL_RenderPresent(renderer);

    SDL_Delay(16);
  }

  end_sdl(1, "Normal ending", window, renderer);
  return EXIT_SUCCESS;
}
