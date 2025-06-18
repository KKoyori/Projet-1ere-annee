#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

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

typedef Point (*RotationFunc)(Point z_p, Point z0, double theta_max, double d0,
                              double d1, double dmax);

// zoom
double attenuation(double distance, double a_max);
double inverse_attenuation(double distance, double a_max);
void zoom_image_struct_base(const Image *src, Image *dst, double a_x, double a_y);
void zoom_image_struct(const Image *src, Image *dst,
                       double a_x, double a_y,
                       int clic_x, int clic_y,
                       double (*attenuation)(double, double));
Image wrap_surface(SDL_Surface *surface);

//translation
void translate_image_struct(const Image *src, Image *dst, double trans_x,
                            double trans_y, int clic_x, int clic_y,
                            double (*attenuation)(double, double));

//rotation
double deg2rad(double deg);
void rotate_image_struct(const Image *src, Image *dst, double angle_degrees);

//rotation_région_anim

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