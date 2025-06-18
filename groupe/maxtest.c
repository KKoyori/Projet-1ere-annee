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

typedef Point (*RotationFunc)(Point z_p, Point z0, double theta_max, double d0,
                              double d1, double dmax);

// Déclarations des fonctions
Image gen_image(int largeur, int hauteur, SDL_PixelFormat *format);
void charger_image(Image *img, const char *path, SDL_PixelFormat *format);
Point rotation_classique(Point z_p, Point z0, double theta_max, double d0,
                         double d1, double dmax);
Point rotation_sinusoidale(Point z_p, Point z0, double theta_max, double d0,
                           double d1, double dmax);
void animation_rotation(SDL_Renderer *renderer, Image originale,
                        Image destination, Point *z0, RotationFunc func,
                        double theta_max, double d0, double d1, double dmax,
                        Uint32 couleur_defaut, int delay_ms);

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

// Rotation classique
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

// Rotation sinusoidale
Point rotation_sinusoidale(Point z_p, Point z0, double theta_max, double d0,
                           double d1, double dmax) {
  double dx = z_p.x - z0.x;
  double dy = z_p.y - z0.y;
  double mod_z = sqrt(dx * dx + dy * dy);
  Point z = z_p;

  if (mod_z > d0) {
    double angle = 0;
    if (mod_z <= dmax) {
      angle = -theta_max * sin(M_PI * (mod_z - d0) / (dmax - d0));
    } else if (mod_z <= d1) {
      angle = -theta_max - theta_max * sin(M_PI * (mod_z - dmax) / (d1 - dmax));
    }

    double x = z_p.x - z0.x;
    double y = z_p.y - z0.y;
    z.x = cos(angle) * x - sin(angle) * y + z0.x;
    z.y = sin(angle) * x + cos(angle) * y + z0.y;
  }

  return z;
}

// Animation générique avec fonction de rotation passée en paramètre
void animation_rotation(SDL_Renderer *renderer, Image originale,
                        Image destination, Point *z0, RotationFunc func,
                        double theta_max, double d0, double d1, double dmax,
                        Uint32 couleur_defaut, int delay_ms) {
  SDL_bool running = SDL_TRUE;

  while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT ||
          (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE)) {
        running = SDL_FALSE;
      } else if (event.type == SDL_KEYDOWN) {
        switch (event.key.keysym.sym) {
        case SDLK_q:
          z0->x -= 10;
          break;
        case SDLK_d:
          z0->x += 10;
          break;
        case SDLK_s:
          z0->y -= 10;
          break;
        case SDLK_z:
          z0->y += 10;
          break;
        }
      }
    }

    for (int i = 0; i < destination.hauteur; i++) {
      for (int j = 0; j < destination.largeur; j++) {
        Point z_p = {
            .x = j + 0.5,
            .y = destination.hauteur - i - 0.5,
        };

        Point z = func(z_p, *z0, theta_max, d0, d1, dmax);

        int u = (int)(originale.hauteur - z.y);
        int v = (int)(z.x);

        if (u >= 0 && u < originale.hauteur && v >= 0 &&
            v < originale.largeur) {
          destination.pixels[i * destination.largeur + j] =
              originale.pixels[u * originale.largeur + v];
        } else {
          destination.pixels[i * destination.largeur + j] = couleur_defaut;
        }
      }
    }

    SDL_Texture *texture = SDL_CreateTexture(
        renderer, destination.format->format, SDL_TEXTUREACCESS_STREAMING,
        destination.largeur, destination.hauteur);
    SDL_UpdateTexture(texture, NULL, destination.pixels,
                      destination.largeur * sizeof(Uint32));
    SDL_RenderCopy(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);
    SDL_DestroyTexture(texture);
    SDL_Delay(delay_ms);
  }
}

// Fonction principale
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

  // Choix de la fonction de rotation
  SDL_bool running = SDL_TRUE;
  printf("Menu : \n");
  printf("& : animation de rotation basique \n");
  printf("é : animation de rotation sinusoîdale \n");
  printf("ESC : quitter \n");
  while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_KEYDOWN) {
        if (event.key.keysym.sym == SDLK_1) {
          // Animation avec rotation classique
          printf("z pour aller en haut \n");
          printf("s pour aller en bas \n");
          printf("q pour aller à gauche \n");
          printf("d pour aller à droite \n");
          animation_rotation(renderer, image_originale, image_destination, &z0,
                             rotation_classique, M_PI / 8, 50, 200, 125,
                             couleur_defaut, 30);
        } else if (event.key.keysym.sym == SDLK_2) {
          // Animation avec rotation sinusoidale
          printf("z pour aller en haut \n");
          printf("s pour aller en bas \n");
          printf("q pour aller à gauche \n");
          printf("d pour aller à droite \n");
          animation_rotation(renderer, image_originale, image_destination, &z0,
                             rotation_sinusoidale, M_PI / 8, 50, 200, 125,
                             couleur_defaut, 30);
        } else if (event.key.keysym.sym == SDLK_ESCAPE) {
          running = SDL_FALSE;
        }
      }
    }
  }

  free(image_originale.pixels);
  free(image_destination.pixels);

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_FreeFormat(format);
  IMG_Quit();
  SDL_Quit();

  return 0;
}