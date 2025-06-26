#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int x;
  int y;
} Point;

typedef struct {
  int largeur;
  int hauteur;
  Uint32 *pixels;
  SDL_PixelFormat *format;
} Image;

// Définir un type pour une fonction de rotation
typedef Point (*Transformation)(Point z_p, Point z0, double theta_max,
                                double d0, double d1, double dmax);

// Génération d'une image vide
Image gen_image(int largeur, int hauteur, SDL_PixelFormat *format) {
  Image img;
  img.largeur = largeur;
  img.hauteur = hauteur;
  img.format = format;
  img.pixels = (Uint32 *)malloc(largeur * hauteur * sizeof(Uint32));
  if (!img.pixels) {
    fprintf(stderr, "Erreur d'allocation mémoire\n");
    exit(EXIT_FAILURE);
  }
  return img;
}

// Chargement d'une image
void charger_image(Image *img, const char *path, SDL_PixelFormat *format) {
  SDL_Surface *surface = IMG_Load(path);
  if (!surface) {
    fprintf(stderr, "Erreur lors du chargement de l'image : %s\n",
            IMG_GetError());
    exit(EXIT_FAILURE);
  }

  SDL_Surface *converted_surface =
      SDL_ConvertSurfaceFormat(surface, format->format, 0);

  img->largeur = converted_surface->w;
  img->hauteur = converted_surface->h;
  img->format = format;
  img->pixels = (Uint32 *)malloc(img->largeur * img->hauteur * sizeof(Uint32));

  if (!img->pixels) {
    fprintf(stderr, "Erreur d'allocation mémoire\n");
    exit(EXIT_FAILURE);
  }

  memcpy(img->pixels, converted_surface->pixels,
         img->largeur * img->hauteur * sizeof(Uint32));

  SDL_FreeSurface(converted_surface);
  SDL_FreeSurface(surface);
}

Point rotation_classique(Point z_p, Point z0, double theta_max, double d0,
                         double d1, double dmax) {
  double dx = z_p.x - z0.x;
  double dy = z_p.y - z0.y;
  double mod_z = sqrt(dx * dx + dy * dy);
  Point z = z_p;

  if (mod_z > d0) {
    double angle = 0;
    if (mod_z <= dmax) {
      angle = -theta_max / (dmax - d0) * (mod_z - d0);
    } else if (mod_z <= d1) {
      angle = -theta_max - theta_max / (d1 - dmax) * (mod_z - dmax);
    }

    double x = z_p.x - z0.x;
    double y = z_p.y - z0.y;
    z.x = cos(angle) * x - sin(angle) * y + z0.x;
    z.y = sin(angle) * x + cos(angle) * y + z0.y;
  }

  return z;
}

// Mise à jour de la fonction de transformation
void applique_transformation(Image originale, Image destination, Point z0,
                             Transformation transformation, double theta_max,
                             double d0, double d1, double dmax,
                             Uint32 couleur_defaut) {
  for (int i = 0; i < destination.hauteur; i++) {
    for (int j = 0; j < destination.largeur; j++) {
      // Conversion indices (i, j) en point complexe z_p
      Point z_p = {
          .x = j + 0.5,
          .y = destination.hauteur - i - 0.5,
      };

      // Appliquer la transformation personnalisée
      Point z = transformation(z_p, z0, theta_max, d0, d1, dmax);

      // Conversion coordonnées complexes z en indices (u, v)
      int u = (int)(originale.hauteur - z.y);
      int v = (int)(z.x);

      // Vérification des limites pour éviter les bordures noires
      u = SDL_clamp(u, 0, originale.hauteur - 1);
      v = SDL_clamp(v, 0, originale.largeur - 1);

      // Copier le pixel transformé dans l'image destination
      if (u >= 0 && u < originale.hauteur && v >= 0 && v < originale.largeur) {
        destination.pixels[i * destination.largeur + j] =
            originale.pixels[u * originale.largeur + v];
      } else {
        destination.pixels[i * destination.largeur + j] = couleur_defaut;
      }
    }
  }
}

// Animation pilotable avec fonction personnalisée
void fonc_princ(SDL_Renderer *renderer, Image originale, Image destination,
                Point *z0, Transformation transformation, double theta_max,
                double d0, double d1, double dmax, Uint32 couleur_defaut) {
  SDL_bool running = SDL_TRUE;

  Uint32 start_time = SDL_GetTicks(); // Temps de départ en millisecondes
  Uint32 duration = 5000; // Durée de la transformation en millisecondes

  while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = SDL_FALSE;
      } else if (event.type == SDL_KEYDOWN) {
        if (event.key.keysym.sym == SDLK_ESCAPE) {
          running = SDL_FALSE;
        }
      }
    }

    // Temps écoulé
    Uint32 current_time = SDL_GetTicks();
    Uint32 elapsed_time = current_time - start_time;

    // Calcul de theta_max actuel (interpolation)
    double theta = theta_max;
    if (elapsed_time < duration) {
      theta = theta_max * (1.0 - (double)elapsed_time / duration);
    } else {
      theta = 0; // Après la durée, l'image redevient normale
    }

    // Appliquer la transformation
    applique_transformation(originale, destination, *z0, transformation, theta,
                            d0, d1, dmax, couleur_defaut);

    // Afficher l'image transformée
    SDL_Texture *texture = SDL_CreateTexture(
        renderer, destination.format->format, SDL_TEXTUREACCESS_STREAMING,
        destination.largeur, destination.hauteur);
    SDL_UpdateTexture(texture, NULL, destination.pixels,
                      destination.largeur * sizeof(Uint32));
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);
    SDL_DestroyTexture(texture);

    // Arrêter après 5 secondes si nécessaire
    if (elapsed_time >= duration) {
      break;
    }

    SDL_Delay(16); // Limiter à environ 60 FPS
  }
}

int main() {
  if (SDL_Init(SDL_INIT_VIDEO) != 0 || IMG_Init(IMG_INIT_PNG) != IMG_INIT_PNG) {
    fprintf(stderr, "Erreur d'initialisation de SDL2 : %s\n", SDL_GetError());
    exit(EXIT_FAILURE);
  }

  SDL_Window *window =
      SDL_CreateWindow("Pilotage Transformation Image", SDL_WINDOWPOS_CENTERED,
                       SDL_WINDOWPOS_CENTERED, 800, 600, SDL_WINDOW_SHOWN);
  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  SDL_PixelFormat *format = SDL_AllocFormat(SDL_PIXELFORMAT_ARGB8888);

  Image image_originale;
  charger_image(&image_originale, "chat.jpg", format);

  Image image_destination =
      gen_image(image_originale.largeur, image_originale.hauteur, format);

  Point z0 = {image_originale.largeur / 2.0, image_originale.hauteur / 2.0};
  // Point z0 = {500, 500};
  Uint32 couleur_defaut = SDL_MapRGB(format, 0, 0, 0);

  // Calcul de la distance maximale à partir du centre

  Point z0 = {image_originale.largeur / 2.0, image_originale.hauteur / 2.0};
  double largeur = image_originale.largeur;
  double hauteur = image_originale.hauteur;
  double d_coin =
      sqrt((largeur / 2) * (largeur / 2) + (hauteur / 2) * (hauteur / 2));

  double d0 = 10; // Petite zone centrale non transformée
  double dmax =
      0.95 * d_coin;  // Transformation active jusqu'à 95% de la diagonale
  double d1 = d_coin; // Transformation constante après dmax

  fonc_princ(renderer, image_originale, image_destination, &z0,
             rotation_classique, M_PI / 2, d0, d1, dmax, couleur_defaut);

  free(image_originale.pixels);
  free(image_destination.pixels);

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_FreeFormat(format);
  IMG_Quit();
  SDL_Quit();

  return 0;
}