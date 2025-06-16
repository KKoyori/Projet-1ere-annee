#include <SDL2/SDL.h>
#include <stdio.h>

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    SDL_bool program_on = SDL_TRUE;
    SDL_Event event;
    SDL_Window *window_1 = NULL;

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        SDL_Log("Error : SDL initialisation - %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    // taille de l'écran
    SDL_DisplayMode dm;
    SDL_GetCurrentDisplayMode(0, &dm);
    int screen_w = dm.w;
    int screen_h = dm.h;

    // taille de base pour pouvoir modifier plus rapidement
    int w_width = 400, w_height = 300;
    int x1 = 100, y1 = 100;

    window_1 = SDL_CreateWindow("Exercice SDL",
                                x1, y1, w_width, w_height,
                                SDL_WINDOW_RESIZABLE);
    if (!window_1)
    {
        SDL_Log("Error : SDL window creation - %s\n", SDL_GetError());
        SDL_Quit();
        exit(EXIT_FAILURE);
    }

    while (program_on)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                program_on = SDL_FALSE;

            else if (event.type == SDL_WINDOWEVENT &&
                     event.window.event == SDL_WINDOWEVENT_CLOSE)
            {
                SDL_DestroyWindow(window_1);
                window_1 = NULL;
                program_on = SDL_FALSE;
            }
        }

        const Uint8 *keystates = SDL_GetKeyboardState(NULL); // fluidité

        // déplacement
        if (keystates[SDL_SCANCODE_W])
            y1 -= 5;
        if (keystates[SDL_SCANCODE_S])
            y1 += 5;
        if (keystates[SDL_SCANCODE_A])
            x1 -= 5;
        if (keystates[SDL_SCANCODE_D])
            x1 += 5;

        // taille
        if (keystates[SDL_SCANCODE_UP])
            w_height += 5;
        if (keystates[SDL_SCANCODE_DOWN])
            w_height -= 5;
        if (keystates[SDL_SCANCODE_RIGHT])
            w_width += 5;
        if (keystates[SDL_SCANCODE_LEFT])
            w_width -= 5;

        // limitation des tailles min et max
        if (w_width < 100)
            w_width = 100;
        if (w_height < 100)
            w_height = 100;
        if (w_width > screen_w)
            w_width = screen_w;
        if (w_height > screen_h)
            w_height = screen_h;

        // récupération des bordures au cas ou pour ne pas que la fenetre sorte de l'écran
        int top, left, bottom, right;
        SDL_GetWindowBordersSize(window_1, &top, &left, &bottom, &right);

        // la fenêtre ne sort pas de l'écran
        if (x1 < 0)
            x1 = 0;
        if (y1 < 35)
            y1 = 35; // le haut de l'écran ne correspond pas à 0 après test
        if (x1 + w_width + left + right > screen_w)
            x1 = screen_w - (w_width + left + right);
        if (y1 + w_height + top + bottom > screen_h)
            y1 = screen_h - (w_height + top + bottom);

        if (window_1)
        {
            SDL_SetWindowPosition(window_1, x1, y1);
            SDL_SetWindowSize(window_1, w_width, w_height);
        }

        SDL_Delay(20); // fluidité
    }

    if (window_1)
        SDL_DestroyWindow(window_1);
    SDL_Quit();
    return 0;
}
