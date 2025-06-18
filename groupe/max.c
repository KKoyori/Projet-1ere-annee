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
  int largeur;
  int hauteur;
  Uint32 *pixels;
  SDL_PixelFormat *format;
} Image;

// Fonction pour allouer une matrice d'image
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

// Fonction pour charger une image depuis un fichier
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

// Application de la transformation et affichage
void rotation(SDL_Renderer *renderer, Image originale, Image destination,
              Point z0, double theta_max, double d0, double d1, double dmax,
              Uint32 couleur_defaut) {
  for (int i = 0; i < destination.hauteur; i++) {
    for (int j = 0; j < destination.largeur; j++) {
      // Conversion indices (i, j) en point complexe z_p
      Point z_p = {
          .x = j + 0.5,
          .y = destination.hauteur - i - 0.5,
      };

      // Transformation inverse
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

      // Conversion coordonnées complexes z en indices (u, v)
      int u = (int)(originale.hauteur - z.y);
      int v = (int)(z.x);

      // Vérification et copie des pixels
      if (u >= 0 && u < originale.hauteur && v >= 0 && v < originale.largeur) {
        destination.pixels[i * destination.largeur + j] =
            originale.pixels[u * originale.largeur + v];
      } else {
        destination.pixels[i * destination.largeur + j] = couleur_defaut;
      }
    }
  }

  // Affichage de l'image transformée
  SDL_Texture *texture = SDL_CreateTexture(
      renderer, destination.format->format, SDL_TEXTUREACCESS_STREAMING,
      destination.largeur, destination.hauteur);
  SDL_UpdateTexture(texture, NULL, destination.pixels,
                    destination.largeur * sizeof(Uint32));
  SDL_RenderCopy(renderer, texture, NULL, NULL);
  SDL_RenderPresent(renderer);
  SDL_DestroyTexture(texture);
}

void animation_rotation(SDL_Renderer *renderer, Image originale,
                        Image destination, Point *z0, double theta_max,
                        double d0, double d1, double dmax,
                        Uint32 couleur_defaut, int delay_ms) {
  SDL_bool running = SDL_TRUE;

  while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = SDL_FALSE;
      } else if (event.type == SDL_KEYDOWN) {
        switch (event.key.keysym.sym) {
        case SDLK_ESCAPE:
          running = SDL_FALSE;
          break;
        case SDLK_q: // Déplacer à gauche
          z0->x -= 10;
          break;
        case SDLK_d: // Déplacer à droite
          z0->x += 10;
          break;
        case SDLK_z: // Déplacer vers le haut
          z0->y += 10;
          break;
        case SDLK_s: // Déplacer vers le bas
          z0->y -= 10;
          break;
        }
      }
    }

    // Appel de la fonction de rotation
    rotation(renderer, originale, destination, *z0, theta_max, d0, d1, dmax,
             couleur_defaut);

    // Attente pour fluidité
    SDL_Delay(delay_ms);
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
  Uint32 couleur_defaut = SDL_MapRGB(format, 0, 0, 0);

  // Appel de l'animation pilotable
  animation_rotation(renderer, image_originale, image_destination, &z0,
                     M_PI / 8, 50, 200, 125, couleur_defaut, 30);

  free(image_originale.pixels);
  free(image_destination.pixels);

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_FreeFormat(format);
  IMG_Quit();
  SDL_Quit();

  return 0;
}