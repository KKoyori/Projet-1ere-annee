#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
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

void play_with_texture_1_1(SDL_Texture *my_texture, SDL_Window *window,
                           SDL_Renderer *renderer) {
  SDL_Rect source =
               {0}, // Rectangle définissant la zone de la texture à récupérer
      window_dimensions = {0}, // Rectangle définissant la fenêtre, on
                               // n'utilisera que largeur et hauteur
      destination = {0}; // Rectangle définissant où la zone_source doit être
                         // déposée dans le renderer

  SDL_GetWindowSize(
      window, &window_dimensions.w,
      &window_dimensions.h); // Récupération des dimensions de la fenêtre
  SDL_QueryTexture(my_texture, NULL, NULL, &source.w,
                   &source.h); // Récupération des dimensions de l'image

  destination = window_dimensions; // On fixe les dimensions de l'affichage à
                                   // celles de la fenêtre

  /* On veut afficher la texture de façon à ce que l'image occupe la totalité de
   * la fenêtre */

  SDL_RenderCopy(renderer, my_texture, &source,
                 &destination); // Création de l'élément à afficher
  // SDL_RenderPresent(renderer);  // Affichage
  // SDL_Delay(2000);

  SDL_RenderClear(renderer); // Effacer la fenêtre
}

void play_with_texture_4(SDL_Texture *my_texture, SDL_Window *window,
                         SDL_Renderer *renderer) {
  SDL_Rect source = {0}, // Rectangle définissant la zone totale de la planche
      window_dimensions = {0}, // Rectangle définissant la fenêtre, on
                               // n'utilisera que largeur et hauteur
      destination = {0}, // Rectangle définissant où la zone_source doit être
                         // déposée dans le renderer
      state = {0};       // Rectangle de la vignette en cours dans la planche

  SDL_GetWindowSize(window, // Récupération des dimensions de la fenêtre
                    &window_dimensions.w, &window_dimensions.h);
  SDL_QueryTexture(my_texture, // Récupération des dimensions de l'image
                   NULL, NULL, &source.w, &source.h);

  /* Mais pourquoi prendre la totalité de l'image, on peut n'en afficher qu'un
   * morceau, et changer de morceau :-) */

  int nb_images =
      8; // Il y a 8 vignette dans la ligne de l'image qui nous intéresse
  float zoom = 2; // zoom, car ces images sont un peu petites
  int offset_x = source.w / nb_images, // La largeur d'une vignette de l'image,
                                       // marche car la planche est bien réglée
      offset_y = source.h / 12; // La hauteur d'une vignette de l'image, marche
                                // car la planche est bien réglée

  state.x = 0; // La première vignette est en début de ligne
  state.y =
      3 * offset_y; // On s'intéresse à la 4ème ligne, le bonhomme qui court
  state.w = offset_x; // Largeur de la vignette
  state.h = offset_y; // Hauteur de la vignette

  destination.w = offset_x * zoom; // Largeur du sprite à l'écran
  destination.h = offset_y * zoom; // Hauteur du sprite à l'écran

  destination.y = // La course se fait en milieu d'écran (en vertical)
      (window_dimensions.h - destination.h) / 2;

  int speed = 9;
  for (int x = 0; x < window_dimensions.w - destination.w; x += speed) {
    destination.x = x;   // Position en x pour l'affichage du sprite
    state.x += offset_x; // On passe à la vignette suivante dans l'image
    state.x %= source.w; // La vignette qui suit celle de fin de ligne est
                         // celle de début de ligne

    SDL_RenderClear(
        renderer); // Effacer l'image précédente avant de dessiner la nouvelle
    SDL_RenderCopy(renderer, my_texture, // Préparation de l'affichage
                   &state, &destination);
    SDL_RenderPresent(renderer); // Affichage
    SDL_Delay(80);               // Pause en ms
  }
  SDL_RenderClear(renderer); // Effacer la fenêtre avant de rendre la main
}

void play_with_texture_5(SDL_Texture *bg_texture, SDL_Texture *my_texture,
                         SDL_Window *window, SDL_Renderer *renderer) {
  SDL_Rect source =
               {0}, // Rectangle définissant la zone de la texture à récupérer
      window_dimensions = {0}, // Rectangle définissant la fenêtre, on
                               // n'utilisera que largeur et hauteur
      destination = {0}; // Rectangle définissant où la zone_source doit être
                         // déposée dans le renderer

  SDL_GetWindowSize(window, // Récupération des dimensions de la fenêtre
                    &window_dimensions.w, &window_dimensions.h);
  SDL_QueryTexture(my_texture, NULL,
                   NULL, // Récupération des dimensions de l'image
                   &source.w, &source.h);

  int nb_images = 40; //  Il y a 8 vignette dans la ligne qui nous intéresse
  int nb_images_animation = 1 * nb_images; //
  float zoom = 2;               // zoom, car ces images sont un peu petites
  int offset_x = source.w / 8,  // La largeur d'une vignette de l'image
      offset_y = source.h / 12; // La hauteur d'une vignette de l'image
  SDL_Rect state[40]; // Tableau qui stocke les vignettes dans le bon ordre pour
                      // l'animation

  /* construction des différents rectangles autour de chacune des vignettes de
   * la planche */
  int i = 0;
  for (int y = 0; y < source.h; y += offset_y) {
    for (int x = 0; x < source.w; x += offset_x) {
      state[i].x = x;
      state[i].y = y;
      state[i].w = offset_x;
      state[i].h = offset_y;
      ++i;
    }
  }
  // ivaut 20 en sortie de boucle
  state[15] = state[14] // on fabrique des images 14 et 15 en reprenant la 13
      = state[13]; // donc state[13 à 15] ont la même image, le monstre ne bouge
                   // pas

  for (; i < nb_images;
       ++i) { // reprise du début de l'animation en sens inverse
    state[i] = state[39 - i]; // 20 == 19 ; 21 == 18 ; ... 39 == 0
  }

  destination.w = offset_x * zoom; // Largeur du sprite à l'écran
  destination.h = offset_y * zoom; // Hauteur du sprite à l'écran
  destination.x =
      window_dimensions.w * 0.75; // Position en x pour l'affichage du sprite
  destination.y =
      window_dimensions.h * 0.7; // Position en y pour l'affichage du sprite

  i = 0;
  for (int cpt = 0; cpt < nb_images_animation; ++cpt) {
    play_with_texture_1_1(bg_texture, // identique à play_with_texture_1, où on
                                      // a enlevé l'affichage et la pause
                          window, renderer);
    SDL_RenderCopy(renderer, // Préparation de l'affichage
                   my_texture, &state[i], &destination);
    i = (i + 1) % nb_images;     // Passage à l'image suivante, le modulo car
                                 // l'animation est cyclique
    SDL_RenderPresent(renderer); // Affichage
    SDL_Delay(100);              // Pause en ms
  }
  SDL_RenderClear(renderer); // Effacer la fenêtre avant de rendre la main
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
  window =
      SDL_CreateWindow("sprite", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                       screen.w * 0.66, screen.h * 0.66, SDL_WINDOW_OPENGL);
  if (window == NULL)
    end_sdl(0, "ERROR WINDOW CREATION", window, renderer);

  /* Création du renderer */
  renderer = SDL_CreateRenderer(
      window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
  if (renderer == NULL)
    end_sdl(0, "ERROR RENDERER CREATION", window, renderer);

  ////////////////////////////////////////////////////////////////////////////////

  int i = 0;
  int nb_it = 200;
  SDL_Texture *my_texture;
  my_texture = IMG_LoadTexture(renderer, "Male2.webp");
  SDL_Texture *back;
  back = IMG_LoadTexture(renderer, "image.webp");
  if (my_texture == NULL)
    end_sdl(0, "Echec du chargement de l'image dans la texture", window,
            renderer);

  /*SDL_bool running = SDL_TRUE;
  while (running) {

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      switch (event.type) {
      case SDL_QUIT:
        running = SDL_FALSE;
        break;

      case SDL_KEYDOWN:
        if (event.key.keysym.sym == SDLK_e) {
          running = SDL_FALSE;
        }
      }
    }
    if (i < nb_it) {
      // SDL_RenderClear(renderer);
      // play_with_texture_3(my_texture, window, renderer, i, nb_it);

      // SDL_RenderPresent(renderer);
      // i++;
      // SDL_Delay(30); // Pause en ms
    }
  }*/
  play_with_texture_5(back, my_texture, window, renderer);
  // play_with_texture_4(my_texture, window, renderer);

  /* on referme proprement la SDL */
  end_sdl(1, "Normal ending", window, renderer);
  IMG_Quit();
  SDL_DestroyTexture(my_texture);
  return EXIT_SUCCESS;
}

// clang -14