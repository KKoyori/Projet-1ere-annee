#include <SDL2/SDL.h>
#include <stdio.h>

/************************************/
/*  exemple de création de fenêtres */
/************************************/

int main(int argc, char **argv) {
  (void)argc;
  (void)argv;

  printf("---- Menu ---- \n");
  printf("Arrêter le programme : appuyer sur la touche échap ou cliquer sur la "
         "croix\n");
  printf("Mettre le programme en pause : appuyer sur la touche 'p'\n");
  printf("Déplacer la fenêtre : utiliser les flèches directionnelles\n");
  printf("Agrandir la fenêtre : appuyer sur la touche '+'\n");
  printf("Rétrécir la fenêtre : appuyer sur la touche '-'\n");

  SDL_Window *window_1 = NULL;

  /* Initialisation de la SDL  + gestion de l'échec possible */
  if (SDL_Init(SDL_INIT_VIDEO) != 0) {
    SDL_Log("Error : SDL initialisation - %s\n",
            SDL_GetError()); // l'initialisation de la SDL a échoué
    exit(EXIT_FAILURE);
  }

  /* Création de la fenêtre */
  window_1 =
      SDL_CreateWindow("Fenêtre", // codage en utf8, donc accents possibles
                       0, 0,      // coin haut gauche en haut gauche de l'écran
                       400, 300,  // largeur = 400, hauteur = 300
                       SDL_WINDOW_RESIZABLE); // redimensionnable

  if (window_1 == NULL) {
    SDL_Log("Error : SDL window 1 creation - %s\n",
            SDL_GetError()); // échec de la création de la fenêtre
    SDL_Quit();              // On referme la SDL
    exit(EXIT_FAILURE);
  }

  SDL_bool program_on =
               SDL_TRUE,  // Booléen pour dire que le programme doit continuer
      paused = SDL_FALSE, // Booléen pour dire que le programme est en pause
      event_utile =
          SDL_FALSE; // Booléen pour savoir si on a trouvé un event traité
  SDL_Event event;   // Evènement à traiter

  SDL_bool touche_p_deja_traitee = SDL_FALSE;

  while (program_on) { // La boucle des évènements
    event_utile = SDL_FALSE;

    while (!event_utile &&
           SDL_PollEvent(&event)) { // Tant que on n'a pas trouvé d'évènement
                                    // utile et la file des évènements stockés
                                    // n'est pas vide et qu'on n'a pas
      // terminé le programme Défiler l'élément en tête de file dans 'event'
      switch (event.type) { // En fonction de la valeur du type de cet évènement
      case SDL_QUIT: // Un évènement simple, on a cliqué sur la x de la //
                     // fenêtre
        program_on = SDL_FALSE; // Il est temps d'arrêter le programme
        event_utile = SDL_TRUE;
        break;
      case SDL_KEYDOWN: // Le type de event est : une touche appuyée
                        // comme la valeur du type est SDL_Keydown, dans la
                        // partie 'union' de l'event, plusieurs champs
                        // deviennent pertinents
        switch (event.key.keysym.sym) { // la touche appuyée est ...

        case SDLK_ESCAPE: // echap

          program_on = SDL_FALSE;
          event_utile = SDL_TRUE;
          break;

        case SDLK_p:
          if (!touche_p_deja_traitee) { // Si la touche 'p' n'a pas déjà été
            // traitée
            touche_p_deja_traitee = SDL_TRUE; // On marque la touche 'p' comme
            // déjà traitée
            paused = !paused;
            if (paused)
              printf("Programme en pause\n");
            else
              printf("Programme repris\n");
          }
          event_utile = SDL_TRUE;
          break;

        default: // Une touche appuyée qu'on ne traite pas
          break;
        }
        break;
      case SDL_KEYUP: // Le type de event est : une touche relâchée
        if (event.key.keysym.sym == SDLK_p) {
          touche_p_deja_traitee = SDL_FALSE; // On marque la touche 'p' comme
          // non traitée
        }
        event_utile = SDL_TRUE;
        break;
      default: // Les évènements qu'on n'a pas envisagé
        break;
      }
    }

    int x, y;
    SDL_GetWindowPosition(window_1, &x, &y);

    const Uint8 *keystates =
        SDL_GetKeyboardState(NULL); // Récupère l'état des touches du clavier

    if (!paused) {                      // Si le programme n'est pas en pause
      if (keystates[SDL_SCANCODE_UP]) { // Lorsque la touche flèche haut est
        // enfoncée...
        // printf("Fenêtre 1 : position %d,%d\n", x, y);
        SDL_SetWindowPosition(window_1, x,
                              y - 15); // On déplace la fenêtre vers le haut
      } else if (keystates[SDL_SCANCODE_DOWN]) { // Lorsque la touche flèche bas
        // est enfoncée...
        SDL_SetWindowPosition(window_1, x,
                              y + 15); // On déplace la fenêtre vers le bas
      } else if (keystates[SDL_SCANCODE_LEFT]) { // Lorsque la touche flèche
        // gauche est enfoncée...
        SDL_SetWindowPosition(window_1, x - 15,
                              y); // On déplace la fenêtre vers la gauche
      } else if (keystates[SDL_SCANCODE_RIGHT]) { // Lorsque la touche flèche
        // droite est enfoncée...
        SDL_SetWindowPosition(window_1, x + 15,
                              y); // On déplace la fenêtre vers la droite
      }
      // AGRANDIR / RÉTRÉCIR LA FENÊTRE
      else if (keystates[SDL_SCANCODE_EQUALS]) { // Lorsque la touche '+' est
        // enfoncée...
        int w, h;
        SDL_GetWindowSize(window_1, &w, &h);
        SDL_SetWindowSize(window_1, w + 15, h + 15); // On agrandit la fenêtre
      } else if (keystates[SDL_SCANCODE_MINUS]) { // Lorsque la touche '-' est
        // enfoncée...
        int w, h;
        SDL_GetWindowSize(window_1, &w, &h);
        SDL_SetWindowSize(window_1, w - 15, h - 15); // On rétrécit la fenêtre
      }
    }
    SDL_Delay(5); // Petite pause
  }

  /* et on referme tout ce qu'on a ouvert en ordre inverse de la création */
  SDL_DestroyWindow(window_1); // la fenêtre 1

  SDL_Quit(); // la SDL

  return 0;
}