#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  double x;
  double y;
} Point;

typedef struct {
  int length;             // Hauteur de l'image
  int width;              // Largeur de l'image
  unsigned char *donnees; // Données des pixels (RGB)
} Image;

// Fonction pour allouer une matrice d'image
Image gen_image(int length, int width) {
  Image img;
  img.length = length;
  img.width = width;
  img.donnees = (unsigned char *)malloc(
      length * width * 3 * sizeof(unsigned char)); // 3 octets par pixel (RGB)
  if (!img.donnees) {
    fprintf(stderr, "Erreur d'allocation mémoire\n");
    exit(EXIT_FAILURE);
  }
  return img;
}

// Fonction pour charger une image depuis un fichier
void charger_image(Image *img, const char *path) {
  SDL_Surface *surface = IMG_Load(path);
  if (!surface) {
    fprintf(stderr, "Erreur lors du chargement de l'image : %s\n",
            IMG_GetError());
    exit(EXIT_FAILURE);
  }

  SDL_Surface *rgb_surface =
      SDL_ConvertSurfaceFormat(surface, SDL_PIXELFORMAT_RGB24, 0);

  img->length = rgb_surface->h;
  img->width = rgb_surface->w;
  img->donnees = (unsigned char *)malloc(img->length * img->width * 3 *
                                         sizeof(unsigned char));

  SDL_LockSurface(rgb_surface);
  memcpy(img->donnees, rgb_surface->pixels, img->length * img->width * 3);
  SDL_UnlockSurface(rgb_surface);

  SDL_FreeSurface(rgb_surface);
  SDL_FreeSurface(surface);
}

// Conversion d'un point complexe en coordonnées d'image
Point coordonnee_image_vers_complexe(int i, int j, int L, int C) {
  Point z;
  z.x = j + 0.5;
  z.y = L - i - 0.5;
  return z;
}

// Conversion de coordonnées complexes en indices d'image
void complexe_vers_coordonnee_image(Point z, int L, int C, int *u, int *v) {
  *u = (int)(L - z.y);
  *v = (int)(z.x);
}

// Fonction de rotation
Point rotation(Point z, Point z0, double theta) {
  double x = z.x - z0.x;
  double y = z.y - z0.y;
  Point result;
  result.x = cos(theta) * x - sin(theta) * y + z0.x;
  result.y = sin(theta) * x + cos(theta) * y + z0.y;
  return result;
}

// Transformation inverse
Point transformation_inverse(Point z_prime, Point z0, double theta_max,
                             double d0, double d1, double dmax) {
  double dx = z_prime.x - z0.x;
  double dy = z_prime.y - z0.y;
  double mod_z = sqrt(dx * dx + dy * dy);

  if (mod_z <= d0) {
    return z_prime;
  } else if (mod_z <= dmax) {
    double angle = -theta_max / (dmax - d0) * (mod_z - d0);
    return rotation(z_prime, z0, angle);
  } else if (mod_z <= d1) {
    double angle = -theta_max - theta_max / (d1 - dmax) * (mod_z - dmax);
    return rotation(z_prime, z0, angle);
  } else {
    return z_prime;
  }
}

// Application de la transformation
void applique_transformation(Image originale, Image destination, Point z0,
                             double theta_max, double d0, double d1,
                             double dmax, unsigned char couleur_defaut[3]) {
  for (int i = 0; i < destination.length; i++) {
    for (int j = 0; j < destination.width; j++) {
      Point z_p = coordonnee_image_vers_complexe(i, j, destination.length,
                                                 destination.width);
      Point z = transformation_inverse(z_p, z0, theta_max, d0, d1, dmax);

      int u, v;
      complexe_vers_coordonnee_image(z, originale.length, originale.width, &u,
                                     &v);

      if (u >= 0 && u < originale.length && v >= 0 && v < originale.width) {
        for (int k = 0; k < 3; k++) {
          destination.donnees[(i * destination.width + j) * 3 + k] =
              originale.donnees[(u * originale.width + v) * 3 + k];
        }
      } else {
        for (int k = 0; k < 3; k++) {
          destination.donnees[(i * destination.width + j) * 3 + k] =
              couleur_defaut[k];
        }
      }
    }
  }
}

// Affichage de l'image avec SDL2
void afficher_image(SDL_Renderer *renderer, Image img) {
  SDL_Texture *texture =
      SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB24,
                        SDL_TEXTUREACCESS_STREAMING, img.width, img.length);
  SDL_UpdateTexture(texture, NULL, img.donnees, img.width * 3);
  SDL_RenderCopy(renderer, texture, NULL, NULL);
  SDL_RenderPresent(renderer);
  SDL_DestroyTexture(texture);
}

int main() {
  if (SDL_Init(SDL_INIT_VIDEO) != 0 || IMG_Init(IMG_INIT_PNG) != IMG_INIT_PNG) {
    fprintf(stderr, "Erreur d'initialisation de SDL2 : %s\n", SDL_GetError());
    exit(EXIT_FAILURE);
  }

  SDL_Window *window =
      SDL_CreateWindow("Transformation Image", SDL_WINDOWPOS_CENTERED,
                       SDL_WINDOWPOS_CENTERED, 800, 600, SDL_WINDOW_SHOWN);
  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  Image image_originale;
  charger_image(&image_originale, "chat.jpg");

  Image image_destination =
      gen_image(image_originale.length, image_originale.width);

  Point z0 = {250, 250};
  unsigned char couleur_defaut[3] = {0, 0, 0};
  applique_transformation(image_originale, image_destination, z0, M_PI / 8, 50,
                          200, 125, couleur_defaut);

  SDL_bool running = SDL_TRUE;
  while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = SDL_FALSE;
      }
    }

    afficher_image(renderer, image_destination);
  }

  free(image_originale.donnees);
  free(image_destination.donnees);

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  IMG_Quit();
  SDL_Quit();

  return 0;
}
