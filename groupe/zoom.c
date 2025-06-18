#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <math.h>
#include <stdio.h>

#define WIDTH 1200
#define HEIGHT 680

typedef struct
{
    int x;
    int y;
} Point;

typedef struct
{
    int largeur;
    int hauteur;
    Uint32 *pixels;
    SDL_PixelFormat *format;
} Image;

void zoom_x_image_struct(const Image *src, Image *dst, double a)
{
    Point centre = {src->largeur / 2, src->hauteur / 2};

    for (int y = 0; y < dst->hauteur; y++)
    {
        for (int x = 0; x < dst->largeur; x++)
        {
            double dx = x - centre.x;
            double dy = y - centre.y;

            double src_x = dx / a + centre.x;
            double src_y = dy + centre.y;

            int ix = (int)src_x;
            int iy = (int)src_y;

            if (ix >= 0 && ix < src->largeur && iy >= 0 && iy < src->hauteur)
            {
                dst->pixels[y * dst->largeur + x] =
                    src->pixels[iy * src->largeur + ix];
            }
            else
            {
                dst->pixels[y * dst->largeur + x] = SDL_MapRGB(dst->format, 0, 0, 0);
            }
        }
    }
}

double deg2rad(double deg) { return deg * M_PI / 180.0; }

void rotate_image_struct(const Image *src, Image *dst, double angle_degrees)
{
    double angle = deg2rad(angle_degrees);
    double cos_theta = cos(angle);
    double sin_theta = sin(angle);

    Point centre = {src->largeur / 2, src->hauteur / 2};

    for (int y = 0; y < dst->hauteur; y++)
    {
        for (int x = 0; x < dst->largeur; x++)
        {
            Point dst_point = {x, y};
            int dx = dst_point.x - centre.x;
            int dy = dst_point.y - centre.y;

            int src_x = (int)(cos_theta * dx + sin_theta * dy) + centre.x;
            int src_y = (int)(-sin_theta * dx + cos_theta * dy) + centre.y;

            if (src_x >= 0 && src_x < src->largeur && src_y >= 0 &&
                src_y < src->hauteur)
            {
                dst->pixels[y * dst->largeur + x] =
                    src->pixels[src_y * src->largeur + src_x];
            }
            else
            {
                dst->pixels[y * dst->largeur + x] = SDL_MapRGB(dst->format, 0, 0, 0);
            }
        }
    }
}

Image wrap_surface(SDL_Surface *surface)
{
    Image img;
    img.largeur = surface->w;
    img.hauteur = surface->h;
    img.pixels = (Uint32 *)surface->pixels;
    img.format = surface->format;
    return img;
}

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
        SDL_CreateWindow("Rotation SDL", SDL_WINDOWPOS_CENTERED,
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

    SDL_Surface *rotated = SDL_CreateRGBSurfaceWithFormat(
        0, image->w, image->h, 32, SDL_PIXELFORMAT_ARGB8888);
    if (!rotated)
    {
        printf("Erreur creation surface de rotation : %s\n", SDL_GetError());
        SDL_FreeSurface(image);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    Image src_image = wrap_surface(image);
    Image dst_image = wrap_surface(rotated);

    zoom_x_image_struct(&src_image, &dst_image, 2.0);

    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, rotated);

    SDL_Event e;
    int running = 1;
    while (running)
    {
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
                running = 0;
        }

        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, NULL, NULL);
        SDL_RenderPresent(renderer);
    }

    SDL_FreeSurface(image);
    SDL_FreeSurface(rotated);
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();

    return 0;
}
