#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>

void end_sdl(char ok, char const *msg, SDL_Window *window, SDL_Renderer *renderer)
{
    char msg_formated[255];
    int l;

    if (!ok)
    {
        snprintf(msg_formated, 255, "ERROR : %s > %s\n", msg, SDL_GetError());
        l = strlen(msg_formated);
        SDL_Log("%s", msg_formated);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        IMG_Quit();
        exit(EXIT_FAILURE);
    }
}

SDL_Texture *load_texture_from_image(char *file_image_name, SDL_Window *window, SDL_Renderer *renderer)
{
    SDL_Surface *my_image = NULL;   // Variable de passage
    SDL_Texture *my_texture = NULL; // La texture

    my_image = IMG_Load(file_image_name); // Chargement de l'image dans la surface
                                          // image=SDL_LoadBMP(file_image_name); fonction standard de la SDL,
                                          // uniquement possible si l'image est au format bmp */
    if (my_image == NULL)
        end_sdl(0, "Chargement de l'image impossible", window, renderer);

    my_texture = SDL_CreateTextureFromSurface(renderer, my_image); // Chargement de l'image de la surface vers la texture
    SDL_FreeSurface(my_image);                                     // la SDL_Surface ne sert que comme élément transitoire
    if (my_texture == NULL)
        end_sdl(0, "Echec de la transformation de la surface en texture", window, renderer);

    return my_texture;
}

void play_with_texture_4(SDL_Texture *my_texture,
                         SDL_Window *window,
                         SDL_Renderer *renderer)
{
    SDL_Rect
        source = {0},            // Rectangle définissant la zone totale de la planche
        window_dimensions = {0}, // Rectangle définissant la fenêtre, on n'utilisera que largeur et hauteur
        destination = {0},       // Rectangle définissant où la zone_source doit être déposée dans le renderer
        state = {0};             // Rectangle de la vignette en cours dans la planche

    SDL_GetWindowSize(window, // Récupération des dimensions de la fenêtre
                      &window_dimensions.w,
                      &window_dimensions.h);
    SDL_QueryTexture(my_texture, // Récupération des dimensions de l'image
                     NULL, NULL,
                     &source.w, &source.h);

    /* Mais pourquoi prendre la totalité de l'image, on peut n'en afficher qu'un morceau, et changer de morceau :-) */

    int nb_images = 8; // Il y a 3 vignettes dans la ligne du personnage (par exemple 3 sprites par animation)
    float zoom = 2.0;  // zoom, car ces images sont un peu petites
    int offset_x = 32; // Largeur d'une vignette de sprite
    int offset_y = 48; // Hauteur d'une vignette de sprite

    state.x = 0;            // La première vignette est en début de ligne
    state.y = 3 * offset_y; // On s'intéresse à la 4ème ligne, le bonhomme qui court (vers le bas, par exemple)
    state.w = offset_x;     // Largeur de la vignette
    state.h = offset_y;     // Hauteur de la vignette

    destination.w = offset_x * zoom; // Largeur du sprite à l'écran
    destination.h = offset_y * zoom; // Hauteur du sprite à l'écran

    destination.y = // La course se fait en milieu d'écran (en vertical)
        (window_dimensions.h - destination.h) / 2;

    int speed = 8;
    for (int x = window_dimensions.w - destination.w; x > 0; x -= speed)
    {
        destination.x = x;                 // Position en x pour l'affichage du sprite
        state.x += offset_x;               // On passe à la vignette suivante dans l'image
        state.x %= (offset_x * nb_images); // La vignette qui suit celle de fin de ligne est celle de début de ligne

        SDL_RenderClear(renderer);           // Effacer l'image précédente avant de dessiner la nouvelle
        SDL_RenderCopy(renderer, my_texture, // Préparation de l'affichage
                       &state,
                       &destination);
        SDL_RenderPresent(renderer); // Affichage
        SDL_Delay(80);               // Pause en ms
    }

    SDL_RenderClear(renderer); // Effacer la fenêtre avant de rendre la main
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        SDL_Log("Erreur init SDL: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    if (!(IMG_Init(IMG_INIT_WEBP) & IMG_INIT_WEBP))
    {
        SDL_Log("Erreur init SDL_image pour WebP: %s\n", IMG_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    SDL_Window *window = SDL_CreateWindow("Afficher image WebP",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          800, 600,
                                          SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!window)
        end_sdl(0, "Création fenêtre", window, NULL);

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer)
        end_sdl(0, "Création renderer", window, NULL);

    SDL_Texture *sprite_sheet = load_texture_from_image("sprites/Male3.webp", window, renderer);

    int sprite_width = 32;
    int sprite_height = 48;

    SDL_Rect src_rect = {0, 0, sprite_width, sprite_height};   // 1er sprite
    SDL_Rect dst_rect = {50, 50, sprite_width, sprite_height}; // Position dans la fenêtre

    SDL_bool program_on = SDL_TRUE;
    SDL_Event event;

    while (program_on)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                program_on = SDL_FALSE;

            else if (event.type == SDL_WINDOWEVENT &&
                     event.window.event == SDL_WINDOWEVENT_CLOSE)
            {
                SDL_DestroyWindow(window);
                window = NULL;
                program_on = SDL_FALSE;
            }
        }
        play_with_texture_4(sprite_sheet, window, renderer);
    }

    SDL_DestroyTexture(sprite_sheet);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
    return EXIT_SUCCESS;
}
