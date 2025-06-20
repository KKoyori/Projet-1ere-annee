#include "transformations_images.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 1200
#define HEIGHT 680

int main(void) {
  int rotation_verrouillee = 0;
  if (SDL_Init(SDL_INIT_VIDEO) != 0 || !(IMG_Init(IMG_INIT_JPG | IMG_INIT_PNG) &
                                         (IMG_INIT_JPG | IMG_INIT_PNG))) {
    fprintf(stderr, "Erreur d'initialisation SDL ou IMG : %s\n",
            SDL_GetError());
    return EXIT_FAILURE;
  }

  SDL_Window *window =
      SDL_CreateWindow("Transformations images", SDL_WINDOWPOS_CENTERED,
                       SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
  SDL_PixelFormat *format = SDL_AllocFormat(SDL_PIXELFORMAT_ARGB8888);

  SDL_Surface *loaded = IMG_Load("chat.jpg");
  if (!loaded) {
    fprintf(stderr, "Erreur chargement image : %s\n", IMG_GetError());
    return EXIT_FAILURE;
  }

  SDL_Surface *image =
      SDL_ConvertSurfaceFormat(loaded, SDL_PIXELFORMAT_ARGB8888, 0);
  SDL_FreeSurface(loaded);

  SDL_Surface *modified = SDL_CreateRGBSurfaceWithFormat(
      0, image->w, image->h, 32, SDL_PIXELFORMAT_ARGB8888);
  SDL_BlitSurface(image, NULL, modified, NULL);

  SDL_Surface *original = SDL_ConvertSurface(image, image->format, 0);
  SDL_Surface *rotated = SDL_CreateRGBSurfaceWithFormat(
      0, image->w, image->h, 32, SDL_PIXELFORMAT_ARGB8888);

  Image src_image = wrap_surface(image);
  Image dst_image = wrap_surface(modified);
  Image original_image = wrap_surface(original);
  Image rotated_image = wrap_surface(rotated);

  SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, image);
  int running = 1;
  int mode = 0;         // 0 = menu, 1 = zoom, 2 = rotation
  int mode_inverse = 0; // pour le zoom

  Point z0 = {src_image.largeur / 2.0, src_image.hauteur / 2.0};
  Uint32 couleur_defaut = SDL_MapRGB(format, 0, 0, 0);

  printf("=== MENU PRINCIPAL ===\n");
  printf("r : Mode rotation\n");
  printf("z : Mode zoom et translation\n");
  printf("ECHAP : Quitter\n");

  SDL_Event e;
  while (running) {
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT ||
          (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE))
        running = 0;

      if (rotation_verrouillee)
        continue;

      if (e.type == SDL_KEYDOWN) {
        SDL_Keycode key = e.key.keysym.sym;

        if (mode == 0) {
          if (key == SDLK_r) {
            mode = 2;
            printf("Mode Rotation activé\n");
            printf("1 : Rotation classique\n");
            printf("2 : Rotation sinusoïdale\n");
            printf("3 : Rotation normale (90°)\n");
            printf("echap : Reset\n");
          } else if (key == SDLK_z) {
            mode = 1;
            printf("Mode Zoom + Translation activé\n");
            printf("1 : Zoom sur le point\n");
            printf("2 : Zoom autour du point\n");
            printf("a : Zoom global 2x\n");
            printf("Clic gauche : Zoom local (Shift + clic gauche : "
                   "Translation)\n");
            printf("Clic droit : Réinitialiser\n");
          }
        } else if (mode == 1) // ZOOM + TRANSLATION
        {
          if (key == SDLK_1) {
            mode_inverse = 0;
            printf("Zoom sur le point\n");
            printf("--------------------------------\n");
            printf("Mode Zoom + Translation activé\n");
            printf("1 : Zoom sur le point\n");
            printf("2 : Zoom autour du point\n");
            printf("a : Zoom global 2x\n");
            printf("Clic gauche : Zoom local (Shift + clic gauche : "
                   "Translation)\n");
            printf("Clic droit : Réinitialiser\n");
          } else if (key == SDLK_2) {
            mode_inverse = 1;
            printf("Zoom autour du point\n");
            printf("--------------------------------\n");
            printf("Mode Zoom + Translation activé\n");
            printf("1 : Zoom sur le point\n");
            printf("2 : Zoom autour du point\n");
            printf("a : Zoom global 2x\n");
            printf("Clic gauche : Zoom local (Shift + clic gauche : "
                   "Translation)\n");
            printf("Clic droit : Réinitialiser\n");
          } else if (key == SDLK_a) {
            zoom_image_struct_base(&src_image, &dst_image, 2.0,
                                   2.0); // on peut modif les params 2.0
            SDL_BlitSurface(modified, NULL, image, NULL);
            SDL_DestroyTexture(texture);
            texture = SDL_CreateTextureFromSurface(renderer, image);
            printf("Zoom global\n");
            printf("--------------------------------\n");
            printf("Mode Zoom + Translation activé\n");
            printf("1 : Zoom sur le point\n");
            printf("2 : Zoom autour du point\n");
            printf("a : Zoom global 2x\n");
            printf("Clic gauche : Zoom local (Shift + clic gauche : "
                   "Translation)\n");
            printf("Clic droit : Réinitialiser\n");
          }
        } else if (mode == 2) // rotation
        {
          if (key == SDLK_1) {
            printf("z : haut\n");
            printf("q : gauche\n");
            printf("s : bas\n");
            printf("d : droite\n");
            animation_rotation(renderer, original_image, dst_image, &z0,
                               rotation_classique, M_PI / 8, 50, 200, 125,
                               couleur_defaut, 30);
          } else if (key == SDLK_2) {
            printf("z : haut\n");
            printf("q : gauche\n");
            printf("s : bas\n");
            printf("d : droite\n");
            animation_rotation(renderer, original_image, dst_image, &z0,
                               rotation_sinusoidale, M_PI / 8, 50, 200, 125,
                               couleur_defaut, 30);
          } else if (key == SDLK_3) {
            printf("Rotation normale de 90°\n");
            printf("Mode Rotation activé\n");
            printf("1 : Rotation classique\n");
            printf("2 : Rotation sinusoïdale\n");
            printf("3 : Rotation normale (90°)\n");
            printf("echap : Reset\n");
            rotate_image_struct(&src_image, &rotated_image, 90);
            SDL_BlitSurface(rotated, NULL, image, NULL);
            SDL_BlitSurface(rotated, NULL, modified, NULL);
            src_image = wrap_surface(image);
            dst_image = wrap_surface(modified);
            SDL_DestroyTexture(texture);
            texture = SDL_CreateTextureFromSurface(renderer, image);
            rotation_verrouillee = 1;
          }
        }
      }

      // clic souris pour zoom ou translation
      if (mode == 1 && e.type == SDL_MOUSEBUTTONDOWN) {
        int clic_x = e.button.x;
        int clic_y = e.button.y;

        if (e.button.button == SDL_BUTTON_LEFT) {
          if (SDL_GetModState() & KMOD_SHIFT) {
            // Translation localisée
            printf("Translation locale\n");
            printf("--------------------------------\n");
            printf("Mode Zoom + Translation activé\n");
            printf("1 : Zoom sur le point\n");
            printf("2 : Zoom autour du point\n");
            printf("a : Zoom global 2x\n");
            printf("Clic gauche : Zoom local (Shift + clic gauche : "
                   "Translation)\n");
            printf("Clic droit : Réinitialiser\n");
            translate_image_struct(&src_image, &dst_image, -50.0, 50.0);
          } else {
            // Zoom localisé
            printf("Zoom local\n");
            printf("--------------------------------\n");
            printf("Mode Zoom + Translation activé\n");
            printf("1 : Zoom sur le point\n");
            printf("2 : Zoom autour du point\n");
            printf("a : Zoom global 2x\n");
            printf("Clic gauche : Zoom local (Shift + clic gauche : "
                   "Translation)\n");
            printf("Clic droit : Réinitialiser\n");
            if (mode_inverse)
              zoom_image_struct(&src_image, &dst_image, 2.0, 2.0, clic_x,
                                clic_y, inverse_cible_zoom);
            else
              zoom_image_struct(&src_image, &dst_image, 2.0, 2.0, clic_x,
                                clic_y, cible_zoom);
          }

          SDL_BlitSurface(modified, NULL, image, NULL);
          SDL_DestroyTexture(texture);
          texture = SDL_CreateTextureFromSurface(renderer, image);
          src_image = wrap_surface(image);
          dst_image = wrap_surface(modified);
        } else if (e.button.button == SDL_BUTTON_RIGHT) {
          SDL_BlitSurface(original, NULL, image, NULL);
          SDL_BlitSurface(original, NULL, modified, NULL);
          src_image = wrap_surface(image);
          dst_image = wrap_surface(modified);
          SDL_DestroyTexture(texture);
          texture = SDL_CreateTextureFromSurface(renderer, image);
          rotation_verrouillee = 0;
        }
      }
    }

    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);
  }

  // Clean
  SDL_FreeSurface(image);
  SDL_FreeSurface(modified);
  SDL_FreeSurface(original);
  SDL_FreeSurface(rotated);
  SDL_DestroyTexture(texture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_FreeFormat(format);
  IMG_Quit();
  SDL_Quit();

  return 0;
}
