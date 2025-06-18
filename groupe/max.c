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
  unsigned char *donnees; // Tableau de pixels (RGB)
} Image;

// Fonction pour allouer une matrice d'image
Image gen_image(int largeur, int hauteur) {
  Image img;
  img.largeur = largeur;
  img.hauteur = hauteur;
  img.donnees =
      (unsigned char *)malloc(largeur * hauteur * 3 * sizeof(unsigned char));
  if (!img.donnees) {
    fprintf(stderr, "Erreur d'allocation mémoire\n");
    exit(EXIT_FAILURE);
  }
  return img;
}

// Charger une image à partir d'un fichier
Image chargerImage(const char *nomFichier) {
  // Charger l'image avec SDL_image
  SDL_Surface *surface = IMG_Load(nomFichier);
  if (!surface) {
    fprintf(stderr, "Erreur: Impossible de charger l'image %s! %s\n",
            nomFichier, SDL_GetError());
    exit(EXIT_FAILURE);
  }

  // Convertir la surface SDL en structure Image
  Image image;
  image.largeur = surface->w;
  image.hauteur = surface->h;
  image.donnees =
      (unsigned char *)malloc(image.largeur * image.hauteur * 3 *
                              sizeof(unsigned char)); // 3 canaux pour RGB

  SDL_LockSurface(surface);
  unsigned char *pixels = (unsigned char *)surface->pixels;
  for (int y = 0; y < image.hauteur; y++) {
    for (int x = 0; x < image.largeur; x++) {
      int idx_src = y * surface->pitch + x * 4;          // RGBA format
      int idx_dest = (y * image.largeur + x) * 3;        // RGB format
      image.donnees[idx_dest] = pixels[idx_src];         // R
      image.donnees[idx_dest + 1] = pixels[idx_src + 1]; // G
      image.donnees[idx_dest + 2] = pixels[idx_src + 2]; // B
    }
  }
  SDL_UnlockSurface(surface);
  SDL_FreeSurface(surface);

  return image;
}

// Conversion des coordonnées image vers complexe
Point coordonnee_image_vers_complexe(int i, int j, int hauteur, int largeur) {
  Point z;
  z.x = j + 0.5;
  z.y = hauteur - i - 0.5;
  return z;
}

// Conversion des coordonnées complexes vers image
void complexe_vers_coordonnee_image(Point z, int hauteur, int largeur, int *u,
                                    int *v) {
  *u = (int)(hauteur - z.y);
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
                             double dmax) {
  for (int i = 0; i < destination.hauteur; i++) {
    for (int j = 0; j < destination.largeur; j++) {
      Point z_p = coordonnee_image_vers_complexe(i, j, destination.hauteur,
                                                 destination.largeur);
      Point z = transformation_inverse(z_p, z0, theta_max, d0, d1, dmax);

      int u, v;
      complexe_vers_coordonnee_image(z, originale.hauteur, originale.largeur,
                                     &u, &v);

      if (u >= 0 && u < originale.hauteur && v >= 0 && v < originale.largeur) {
        int idx_dest = (i * destination.largeur + j) * 3;
        int idx_src = (u * originale.largeur + v) * 3;
        destination.donnees[idx_dest] = originale.donnees[idx_src];         // R
        destination.donnees[idx_dest + 1] = originale.donnees[idx_src + 1]; // G
        destination.donnees[idx_dest + 2] = originale.donnees[idx_src + 2]; // B
      } else {
        destination.donnees[(i * destination.largeur + j) * 3] = 0;     // R
        destination.donnees[(i * destination.largeur + j) * 3 + 1] = 0; // G
        destination.donnees[(i * destination.largeur + j) * 3 + 2] = 0; // B
      }
    }
  }
}

// Affichage de l'image avec SDL2
void afficher_image(SDL_Renderer *renderer, Image img) {
  SDL_Texture *texture =
      SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB24,
                        SDL_TEXTUREACCESS_STREAMING, img.largeur, img.hauteur);

  SDL_UpdateTexture(texture, NULL, img.donnees,
                    img.largeur * 3 * sizeof(unsigned char));

  // Définir un rectangle pour correspondre aux dimensions de l'image
  SDL_Rect rect;
  rect.x = 0;
  rect.y = 0;
  rect.w = img.largeur;
  rect.h = img.hauteur;

  // Copier la texture dans ce rectangle
  SDL_RenderClear(renderer);
  SDL_RenderCopy(renderer, texture, NULL, &rect);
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
                       SDL_WINDOWPOS_CENTERED, 1200, 680, SDL_WINDOW_SHOWN);
  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  Image image_originale = chargerImage("chat.jpg");
  Image image_destination =
      gen_image(image_originale.largeur, image_originale.hauteur);

  Point z0 = {image_originale.largeur / 2.0, image_originale.hauteur / 2.0};
  applique_transformation(image_originale, image_destination, z0, M_PI / 8, 50,
                          200, 300);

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
