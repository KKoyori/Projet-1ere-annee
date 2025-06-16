#include <SDL2/SDL.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

typedef struct {
  int x, y;
  int dx, dy;
  int radius;
} Ball;

/*********************************************************************************************************************/
/*                              Programme d'exemple de création de rendu +
 * dessin                                    */
/*********************************************************************************************************************/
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

void draw_decor(SDL_Renderer *renderer, int w, int h) {
  SDL_Rect rectangle;

  SDL_SetRenderDrawColor(renderer, 139, 69,
                         19,   // mode Red, Green, Blue (tous dans 0..255)
                         255); // 0 = transparent ; 255 = opaque

  for (int i = 50; i < w - 100; i += 150) {
    rectangle.x = i;
    rectangle.y = 0;
    rectangle.w = 100;
    rectangle.h = 100;
    SDL_RenderFillRect(renderer, &rectangle);
  }

  /*SDL_SetRenderDrawColor(renderer, 255, 165, 0, 255);
  rectangle.x = w / 2 - 75;
  rectangle.y = h - 25;
  rectangle.w = 100;
  rectangle.h = 25;
  SDL_RenderFillRect(renderer, &rectangle);*/
  // A FAIRE SI ON VEUT FAIRE UN PION JOUEUR

  // SDL_RenderDrawLine(renderer, 0, 0, // x,y du point de la première extrémité
  //                   400, 400);      // x,y seconde extrémité

  /* tracer un cercle n'est en fait pas trivial, voilà le résultat sans algo
   * intelligent ... */
  /*for (float angle = 0; angle < 2 * M_PI; angle += M_PI / 4000) {
    SDL_SetRenderDrawColor(renderer,
                           (cos(angle * 2) + 1) * 255 / 2, // quantité de Rouge
                           (cos(angle * 5) + 1) * 255 / 2, //          de vert
                           (cos(angle) + 1) * 255 / 2,     //          de bleu
                           255);                           // opacité = opaque
    SDL_RenderDrawPoint(renderer,
                        200 + 100 * cos(angle),  // coordonnée en x
                        200 + 150 * sin(angle)); //            en y
  }*/
}

void draw_balle(SDL_Renderer *renderer, Ball *ball) {
  SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
  for (int w = 0; w < ball->radius * 2; w++) {
    for (int h = 0; h < ball->radius * 2; h++) {
      int dx = ball->radius - w;
      int dy = ball->radius - h;
      if ((dx * dx + dy * dy) <= (ball->radius * ball->radius)) {
        SDL_RenderDrawPoint(renderer, ball->x + dx, ball->y + dy);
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

  /*********************************************************************************************************************/
  /*                         Initialisation de la SDL  + gestion de l'échec
   * possible                                   */
  if (SDL_Init(SDL_INIT_VIDEO) != 0)
    end_sdl(0, "ERROR SDL INIT", window, renderer);

  SDL_GetCurrentDisplayMode(0, &screen);
  printf("Résolution écran\n\tw : %d\n\th : %d\n", screen.w, screen.h);

  /* Création de la fenêtre */
  window = SDL_CreateWindow("Jeu de casse-briques", SDL_WINDOWPOS_CENTERED,
                            SDL_WINDOWPOS_CENTERED, screen.w * 0.66,
                            screen.h * 0.66, SDL_WINDOW_OPENGL);
  if (window == NULL)
    end_sdl(0, "ERROR WINDOW CREATION", window, renderer);

  /* Création du renderer */
  renderer = SDL_CreateRenderer(
      window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
  if (renderer == NULL)
    end_sdl(0, "ERROR RENDERER CREATION", window, renderer);

  int screen_w = screen.w * 0.66;
  int screen_h = screen.h * 0.66;

  Ball ball = {screen_w / 2, screen_h / 2, 5, -5, 10};

  /*********************************************************************************************************************/
  /*                                     On dessine dans le renderer */
  /*********************************************************************************************************************/
  /*             Cette partie pourrait avantageusement être remplacée par la
   * boucle évènementielle                     */
  /*draw_decor(renderer, screen_w,
             screen_h);        // appel de la fonction qui crée l'image
  SDL_RenderPresent(renderer); // affichage*/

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
        if (event.key.keysym.sym == SDLK_e) {
          running = SDL_FALSE;
        }
        break;
      }
    }

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    draw_decor(renderer, screen_w, screen_h);
    draw_balle(renderer, &ball);

    SDL_RenderPresent(renderer);
    SDL_Delay(16);
  }

  /* on referme proprement la SDL */
  end_sdl(1, "Normal ending", window, renderer);
  return EXIT_SUCCESS;
}