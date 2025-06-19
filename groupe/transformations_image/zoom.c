#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <math.h>
#include <stdio.h>
#include "transformations_images.h"

#define WIDTH 1200
#define HEIGHT 680

// fonction dite à l'oral que j'ai essayé de reproduire
double cible_zoom(double distance, double a_max)
{
    double sigma = 200.0; // modif + grand = zoom plus loin
    return 1.0 + (a_max - 1.0) * exp(-distance * distance / (2 * sigma * sigma));
}

double inverse_cible_zoom(double distance, double a_max)
{
    double sigma = 400.0; // modif + grand = partie dézoomée plus loin
    return 1.0 + (a_max - 1.0) * (1.0 - exp(-distance * distance / (2 * sigma * sigma)));
}

//zoom a*z fonction donnée dans le document
void zoom_image_struct_base(const Image *src, Image *dst, double a_x, double a_y)
{
    Point centre = {src->largeur / 2, src->hauteur / 2};

    for (int y = 0; y < dst->hauteur; y++)
    {
        for (int x = 0; x < dst->largeur; x++)
        {
            double dx = x - centre.x;
            double dy = y - centre.y;

            double src_x = dx / a_x + centre.x;
            double src_y = dy / a_y + centre.y;

            int ix = (int)src_x;
            int iy = (int)src_y;

            if (ix >= 0 && ix < src->largeur && iy >= 0 && iy < src->hauteur) //si la valeur calculer est valide
            {
                dst->pixels[y * dst->largeur + x] =
                    src->pixels[iy * src->largeur + ix];
            }
            else // si elle est est pas valide on met un pixel noir a la place.
            {
                dst->pixels[y * dst->largeur + x] = SDL_MapRGB(dst->format, 0, 0, 0);
            } // est utile uniquement si a_x ou a_y < 1 (dezoom)
        }
    }
}

void zoom_image_struct(const Image *src, Image *dst,
                       double a_x, double a_y,
                       int clic_x, int clic_y,
                       double (*fonction)(double, double))
{
    for (int y = 0; y < dst->hauteur; y++)
    {
        for (int x = 0; x < dst->largeur; x++)
        {
            double dx = x - clic_x;
            double dy = y - clic_y;

            double distance = sqrt(dx * dx + dy * dy);

            double local_ax = fonction(distance, a_x);
            double local_ay = fonction(distance, a_y);

            double src_x = dx / local_ax + clic_x;
            double src_y = dy / local_ay + clic_y;

            int ix = (int)src_x;
            int iy = (int)src_y;

            if (ix >= 0 && ix < src->largeur && iy >= 0 && iy < src->hauteur)//si la valeur calculer est valide
            {
                dst->pixels[y * dst->largeur + x] =
                    src->pixels[iy * src->largeur + ix];
            }
            else// si elle est est pas valide on met un pixel noir a la place.
            {
                dst->pixels[y * dst->largeur + x] = SDL_MapRGB(dst->format, 0, 0, 0);
            }//en réalité avec les fonctions qu'on a donné on entrera jamais dans le else
            // pour tester on peut prendre une fonction qui dezoom
        }
    }
}

Image wrap_surface(SDL_Surface *surface)
{
    Image img;
    img.largeur = surface->w;
    img.hauteur = surface->h;
    img.pixels = (Uint32 *)surface->pixels; //recup un pointeur pour pouvoir manip les pixels
    img.format = surface->format; //pour ensuite utilisé mapRGB et getRGB
    return img;
}

/*
int main(void)
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("Erreur SDL_Init: %s\n", SDL_GetError());
        return 1;
    }

    if (!(IMG_Init(IMG_INIT_JPG | IMG_INIT_PNG) &
          (IMG_INIT_JPG | IMG_INIT_PNG)))
    {
        printf("Erreur IMG_Init: %s\n", IMG_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Window *window =
        SDL_CreateWindow("Zoom", SDL_WINDOWPOS_CENTERED,
                         SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
    if (!window)
    {
        printf("Erreur création fenêtre: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer =
        SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer)
    {
        printf("Erreur création renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_Surface *loaded = IMG_Load("chat.jpg");
    if (!loaded)
    {
        printf("Erreur chargement image : %s\n", IMG_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_Surface *image =
        SDL_ConvertSurfaceFormat(loaded, SDL_PIXELFORMAT_ARGB8888, 0);
    SDL_FreeSurface(loaded);

    if (!image)
    {
        printf("Erreur conversion format image : %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_Surface *modified = SDL_CreateRGBSurfaceWithFormat(
        0, image->w, image->h, 32, SDL_PIXELFORMAT_ARGB8888);
    if (!modified)
    {
        printf("Erreur création surface modifiée : %s\n", SDL_GetError());
        SDL_FreeSurface(image);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    Image src_image = wrap_surface(image);
    Image dst_image = wrap_surface(modified);
    int mode_inverse = 0; // 0 = normal, 1 = inverse

    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, image);

    SDL_Event e;
    int running = 1;

    SDL_Surface *original = SDL_ConvertSurface(image, image->format, 0);
    if (!original)
    {
        printf("Erreur copie image originale : %s\n", SDL_GetError());
        SDL_FreeSurface(image);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    Image original_image = wrap_surface(original);

    while (running)
    {
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT) // leave
                running = 0;

            else if (e.type == SDL_KEYDOWN)
            {
                if (e.key.keysym.sym == SDLK_KP_1) // pavé numérique 1
                {
                    mode_inverse = 0;
                    printf("Mode : cible_zoom normale\n");
                }
                else if (e.key.keysym.sym == SDLK_KP_2) // pavé numérique 2
                {
                    mode_inverse = 1;
                    printf("Mode : cible_zoom inverse\n");
                }
                else if (e.key.keysym.sym == SDLK_a) // touche 'a'
                {
                    zoom_image_struct_base(&src_image, &dst_image, 2.0, 2.0);

                    SDL_BlitSurface(modified, NULL, image, NULL);
                    SDL_DestroyTexture(texture);
                    texture = SDL_CreateTextureFromSurface(renderer, image);
                }
            }

            // gestion du clic gauche
            else if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT)
            {
                int clic_x = e.button.x;
                int clic_y = e.button.y;

                if (mode_inverse)
                {
                    zoom_image_struct(&src_image, &dst_image, 2.0, 2.0, clic_x, clic_y, inverse_cible_zoom);
                }
                else
                {
                    zoom_image_struct(&src_image, &dst_image, 2.0, 2.0, clic_x, clic_y, cible_zoom);
                }

                SDL_BlitSurface(modified, NULL, image, NULL);
                SDL_DestroyTexture(texture);
                texture = SDL_CreateTextureFromSurface(renderer, image);
            }

            else if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_RIGHT) // remets l'images de base clic droit
            {
                SDL_BlitSurface(original, NULL, image, NULL);
                SDL_DestroyTexture(texture);
                texture = SDL_CreateTextureFromSurface(renderer, image);

                // met aussi à jour src_image pour que le prochain zoom parte de l'image d'origine
                SDL_BlitSurface(original, NULL, image, NULL);
                SDL_BlitSurface(original, NULL, modified, NULL);
                src_image = wrap_surface(image);
            }
        }

        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, NULL, NULL);
        SDL_RenderPresent(renderer);
    }

    SDL_FreeSurface(image);
    SDL_FreeSurface(modified);
    SDL_FreeSurface(original);
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();

    return 0;
}
*/