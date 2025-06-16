#include <SDL2/SDL.h>
#include <stdio.h>

/************************************/
/*  exemple de création de fenêtres */
/************************************/

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    SDL_bool program_on = SDL_TRUE;               // Booléen pour dire que le programme doit continuer
    SDL_Event event;  
    SDL_Window
        *window_1 = NULL, // Future fenêtre de gauche
        *window_2 = NULL; // Future fenêtre de droite

    /* Initialisation de la SDL  + gestion de l'échec possible */
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        SDL_Log("Error : SDL initialisation - %s\n",
                SDL_GetError()); // l'initialisation de la SDL a échoué
        exit(EXIT_FAILURE);
    }

    int x1 = 100, y1 = 100;
    int x2 = 600, y2 = 100;

    /* Création de la fenêtre de gauche */
    window_1 = SDL_CreateWindow(
        "Fenêtre à gauche",    // codage en utf8, donc accents possibles
        x1, y1,                  // coin haut gauche en haut gauche de l'écran
        400, 300,              // largeur = 400, hauteur = 300
        SDL_WINDOW_RESIZABLE); // redimensionnable

    if (window_1 == NULL)
    {
        SDL_Log("Error : SDL window 1 creation - %s\n",
                SDL_GetError()); // échec de la création de la fenêtre
        SDL_Quit();              // On referme la SDL
        exit(EXIT_FAILURE);
    }
    /* Création de la fenêtre de droite */
    window_2 = SDL_CreateWindow(
        "Fenêtre à droite", // codage en utf8, donc accents possibles
        x2, y2,             // à droite de la fenêtre de gauche
        400, 300,           // largeur = 500, hauteur = 300
        0);

    if (window_2 == NULL)
    {
        /* L'init de la SDL : OK
           fenêtre 1 :OK
           fenêtre 2 : échec */
        SDL_Log("Error : SDL window 2 creation - %s\n",
                SDL_GetError());     // échec de la création de la deuxième fenêtre
        SDL_DestroyWindow(window_1); // la première fenétre (qui elle a été créée) doit être détruite
        SDL_Quit();
        exit(EXIT_FAILURE);
    }

    int window_1_open = 1, window_2_open = 1;  // Suivi des fenêtres

     while (program_on) {
        // Gestion des événements classiques
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                program_on = SDL_FALSE;

            else if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_CLOSE) {
                if (event.window.windowID == SDL_GetWindowID(window_1)) {
                    SDL_DestroyWindow(window_1); window_1 = NULL; window_1_open = 0;
                } else if (event.window.windowID == SDL_GetWindowID(window_2)) {
                    SDL_DestroyWindow(window_2); window_2 = NULL; window_2_open = 0;
                }
            }
        }

        if (!window_1_open && !window_2_open)
            program_on = SDL_FALSE;

        // Détection continue des touches appuyées
        const Uint8* keystates = SDL_GetKeyboardState(NULL);

        // Fenêtre 1 (ZQSD)
        if (keystates[SDL_SCANCODE_W]) y1 -= 5;
        if (keystates[SDL_SCANCODE_S]) y1 += 5;
        if (keystates[SDL_SCANCODE_A]) x1 -= 5;
        if (keystates[SDL_SCANCODE_D]) x1 += 5;

        // Fenêtre 2 (IJKL)
        if (keystates[SDL_SCANCODE_I]) y2 -= 5;
        if (keystates[SDL_SCANCODE_K]) y2 += 5;
        if (keystates[SDL_SCANCODE_J]) x2 -= 5;
        if (keystates[SDL_SCANCODE_L]) x2 += 5;

        // Met à jour les positions
        if (window_1) SDL_SetWindowPosition(window_1, x1, y1);
        if (window_2) SDL_SetWindowPosition(window_2, x2, y2);

        SDL_Delay(16);  // ~60 FPS
    }

    if (window_2) SDL_DestroyWindow(window_2);
    if (window_1) SDL_DestroyWindow(window_1);
    SDL_Quit();
    return 0;
}
