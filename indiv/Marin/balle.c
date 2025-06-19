#include <SDL2/SDL.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#define LONGUEUR_TRAINEE 20

void getCouleurArcEnCiel(int i, int *r, int *g, int *b) {
  switch (i % 7) {
  case 0:
    *r = 255;
    *g = 0;
    *b = 0;
    break; // Rouge
  case 1:
    *r = 255;
    *g = 127;
    *b = 0;
    break; // Orange
  case 2:
    *r = 255;
    *g = 255;
    *b = 0;
    break; // Jaune
  case 3:
    *r = 0;
    *g = 255;
    *b = 0;
    break; // Vert
  case 4:
    *r = 0;
    *g = 0;
    *b = 255;
    break; // Bleu
  case 5:
    *r = 75;
    *g = 0;
    *b = 130;
    break; // Indigo
  case 6:
    *r = 148;
    *g = 0;
    *b = 211;
    break; // Violet
  }
}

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

void dessineBalle(SDL_Renderer *renderer, int x, int y, int radius, int r,
                  int g, int b, int h) {
  // Dessine un cercle plein
  SDL_SetRenderDrawColor(renderer, r, g, b,
                         h);             // On change la couleur du dessin
  for (int w = 0; w < radius * 2; w++) { // Fait un carré autour du cercle
    for (int h = 0; h < radius * 2; h++) {
      int dx = radius - w; // Distance du centre
      int dy = radius - h;
      if ((dx * dx + dy * dy) <=
          (radius * radius)) { // Si le point est dans le cercle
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

  window = SDL_CreateWindow("Balle qui rebondit", SDL_WINDOWPOS_CENTERED,
                            SDL_WINDOWPOS_CENTERED, screen.w * 0.66,
                            screen.w * 0.33, SDL_WINDOW_RESIZABLE);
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

  printf("---- Menu ---- \n");
  printf("Arrêter le programme : appuyer sur la touche échap ou cliquer sur la "
         "croix\n");
  printf("Agrandir la fenêtre : appuyer sur la touche 'o'\n");
  printf("Rétrécir la fenêtre : appuyer sur la touche 'i'\n");
  printf("Augmenter la vitesse de la balle : appuyer sur la touche flèche "
         "haut\n");
  printf("Diminuer la vitesse de la balle : appuyer sur la touche flèche "
         "bas\n");
  printf("Il est aussi possible de changer la taille de la fenêtre directement "
         "à la souris\n");
  printf("Activer/désactiver le mode debug : appuyer sur la touche 'd'\n");

  int radius = 15;
  int r = 255, g = 255, b = 255, h = 255;

  int largeurFenetre, hauteurFenetre;
  SDL_GetWindowSize(window, &largeurFenetre, &hauteurFenetre);
  int xBalle = largeurFenetre / 2; // On centre la balle dans la fenêtre
  int yBalle = hauteurFenetre / 2;
  int vitesseX = 10, vitesseY = 10; // Vitesse de la balle
  int directionX = 1;               // 1 = droite, -1 = gauche
  int directionY = 1;               // 1 = bas, -1 = haut

  int compteurRebonds = 0;

  int traineeX[LONGUEUR_TRAINEE] = {
      -1}; // -1 pour pas qu'on voit les balles de la trainées sur l'image
           // (elles sont hors du cadre)
  int traineeY[LONGUEUR_TRAINEE] = {-1};
  int traineeIndice = 0;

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
          SDL_GetWindowSize(window, &largeurFenetre, &hauteurFenetre);
          SDL_SetWindowSize(window, largeurFenetre + 15, hauteurFenetre + 15);
          break;

        case SDLK_i:
          SDL_GetWindowSize(window, &largeurFenetre, &hauteurFenetre);
          SDL_SetWindowSize(window, largeurFenetre - 15, hauteurFenetre - 15);
          break;

        case SDLK_UP:
          vitesseX += 2; // Augmenter la vitesse horizontale
          vitesseY += 2; // Augmenter la vitesse verticale
          break;

        case SDLK_DOWN:
          if (vitesseX > 2)
            vitesseX -= 2;
          if (vitesseY > 2)
            vitesseY -= 2;
          break;

        case SDLK_d:
          if (!touche_d_deja_traitee) {
            touche_d_deja_traitee = SDL_TRUE;
            if (debug) {
              printf("-- Debug mode désactivé --\n");
              debug = SDL_FALSE;
            } else {
              printf("-- Debug mode activé --\n");
              debug = SDL_TRUE;
            }
          }
          event_utile = SDL_TRUE;
          break;

        default:
          break;
        }
        break;

      case SDL_KEYUP: // Le type de event est : une touche relâchée
        if (event.key.keysym.sym == SDLK_d) {
          touche_d_deja_traitee = SDL_FALSE;
        }
        event_utile = SDL_TRUE;
        break;
        break;
      default:
        break;
      }
    }

    if (debug) {
      printf("Position de la balle : %d, %d\n", xBalle, yBalle);
      printf("Vitesse de la balle : %d, %d\n", vitesseX, vitesseY);
      printf("Direction de la balle : %d, %d\n", directionX, directionY);
      printf("Compteur de rebonds : %d\n", compteurRebonds);
    }

    SDL_GetWindowSize(window, &largeurFenetre, &hauteurFenetre);

    // On enregistre la position de la balle dans la traînée
    traineeX[traineeIndice] = xBalle;
    traineeY[traineeIndice] = yBalle;
    traineeIndice = (traineeIndice + 1) % LONGUEUR_TRAINEE;

    // On change la direction de la balle
    xBalle += directionX * vitesseX;
    yBalle += directionY * vitesseY;

    // Vérification des collisions avec les bords de la fenêtre
    if (xBalle - radius <= 0) {
      directionX = 1;  // rebond vers la droite
      xBalle = radius; // bord gauche
      compteurRebonds++;
      radius += 1;
      if (radius > 100)
        radius = 100;
    }

    if (xBalle + radius >= largeurFenetre) {
      directionX = -1;                  // Rebond vers la gauche
      xBalle = largeurFenetre - radius; // bord droit
      compteurRebonds++;
      radius += 1;
      if (radius > 100)
        radius = 100;
    }

    if (yBalle - radius <= 0) {
      directionY = 1;  // Rebond vers le bas
      yBalle = radius; // bord haut
      compteurRebonds++;
      radius += 1;
      if (radius > 100)
        radius = 100;
    }

    if (yBalle + radius >= hauteurFenetre) {
      directionY = -1;                  // Rebond vers le haut
      yBalle = hauteurFenetre - radius; // bord bas
      compteurRebonds++;
      radius += 1;
      if (radius > 50)
        radius = 50;
    }

    // On remet le renderer à zéro
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // noir
    SDL_RenderClear(renderer);

    for (int i = 0; i < LONGUEUR_TRAINEE; i++) {
      int indAParcourir =
          (traineeIndice + i) %
          LONGUEUR_TRAINEE; // C'est pour pouvoir parcourir LONGUEUR_TRAINEE
                            // fois le tableau des trainees

      int r, g, b;
      getCouleurArcEnCiel(i, &r, &g, &b);

      dessineBalle(renderer, traineeX[indAParcourir], traineeY[indAParcourir],
                   radius, r, g, b, 255);
    }

    dessineBalle(renderer, xBalle, yBalle, radius, r, g, b, h);
    SDL_RenderPresent(renderer); // On a affiche le rendu

    SDL_Delay(15);
  }

  end_sdl(1, "Normal ending", window, renderer);
  return EXIT_SUCCESS;
}
