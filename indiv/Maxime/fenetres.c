#include <SDL2/SDL.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
  // Initialisation de la SDL
  printf("Menu : \n");
  printf("Agrandir la fenêtre : R \n");
  printf("Diminuer la fenêtre : T \n ");
  printf("Afficher les dimensions actuelles de la fenêtre : M \n");
  printf("Afficher la position actuelle de la fenêtre : P \n");
  printf("Bouger la fenêtre de 50 pixels à droite : D \n");
  printf("Bouger la fenêtre de 50 pixels à gauche : Q \n");
  printf("Bouger la fenêtre de 50 pixels en haut : Z \n");
  printf("Bouger la fenêtre de 50 pixels en bas : S \n");
  printf("Exit : E \n");
  if (SDL_Init(SDL_INIT_VIDEO) != 0) {
    printf("Erreur d'initialisation de la SDL: %s\n", SDL_GetError());
    return 1;
  }

  // Création de la fenêtre
  SDL_Window *window =
      SDL_CreateWindow("Fenêtre SDL",          // Titre de la fenêtre
                       SDL_WINDOWPOS_CENTERED, // Position X initiale
                       SDL_WINDOWPOS_CENTERED, // Position Y initiale
                       800,                    // Largeur
                       600,                    // Hauteur
                       SDL_WINDOW_RESIZABLE    // Propriétés de la fenêtre
      );

  if (!window) {
    printf("Erreur de création de la fenêtre: %s\n", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  SDL_bool running = SDL_TRUE;

  while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      int x, y;
      SDL_GetWindowPosition(window, &x,
                            &y); // on récupère les coordonnées de la fenêtre
      SDL_DisplayMode mode;
      if (SDL_GetCurrentDisplayMode(0, &mode) != 0) {
        printf("Erreur lors de la récupération des dimensions de l'écran : "
               "%s\n",
               SDL_GetError());
      }
      int c, v;
      SDL_GetWindowSize(window, &c, &v);
      switch (event.type) {
      case SDL_QUIT:
        running = SDL_FALSE;
        break;

      case SDL_KEYDOWN:

        if (event.key.keysym.sym == SDLK_q) {
          // Déplacement de la fenêtre
          if (x - 50 < 0) {
            SDL_SetWindowPosition(window, 0, y);
          } else {
            SDL_SetWindowPosition(window, x - 50, y);
          }
        } else if (event.key.keysym.sym == SDLK_s) {
          if (y + v + 50 > mode.h) {
            SDL_SetWindowPosition(window, x, mode.h - v);
          } else {
            SDL_SetWindowPosition(window, x, y + 50);
          }

        } else if (event.key.keysym.sym == SDLK_d) {
          if (x + c + 50 > mode.w) {
            SDL_SetWindowPosition(window, mode.w - c, y);
          } else {
            SDL_SetWindowPosition(window, x + 50, y);
          }
        } else if (event.key.keysym.sym == SDLK_z) {
          if (y - 50 < 0) {
            SDL_SetWindowPosition(window, x, 0);
          } else {
            SDL_SetWindowPosition(window, x, y - 50);
          }
        } else if (event.key.keysym.sym == SDLK_r) {
          // Redimensionnement de la fenêtre
          SDL_SetWindowSize(window, c + 5, v + 5);
        } else if (event.key.keysym.sym == SDLK_t) {
          // Redimensionnement de la fenêtre
          SDL_SetWindowSize(window, c - 5, v - 5);
        } else if (event.key.keysym.sym == SDLK_p) {
          // Récupération de la position de la fenêtre
          int x, y;
          SDL_GetWindowPosition(window, &x, &y);
          printf("Position de la fenêtre : x=%d, y=%d\n", x, y);
        } else if (event.key.keysym.sym == SDLK_m) {
          // Récupération des dimensions de la fenêtre
          int w, h;
          SDL_GetWindowSize(window, &w, &h);
          printf("Taille de la fenêtre : largeur=%d, hauteur=%d\n", w, h);
        } else if (event.key.keysym.sym == SDLK_e) {
          running = SDL_FALSE;
        }

        else if (event.key.keysym.sym == SDLK_d) {
          // Récupération des dimensions de l'écran
          SDL_DisplayMode mode;
          if (SDL_GetCurrentDisplayMode(0, &mode) == 0) {
            printf("Dimensions de l'écran : largeur=%d, hauteur=%d\n", mode.w,
                   mode.h);
          } else {
            printf("Erreur lors de la récupération des dimensions de l'écran : "
                   "%s\n",
                   SDL_GetError());
          }
        }
        break;
      }
    }
  }

  // Destruction de la fenêtre et arrêt de la SDL
  SDL_DestroyWindow(window);
  SDL_Quit();

  return 0;
}
