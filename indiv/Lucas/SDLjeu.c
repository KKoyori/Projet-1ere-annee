#include <SDL2/SDL.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define TAILLE_CASE 32
#define LARGEUR_GRILLE 20
#define HAUTEUR_GRILLE 15

#define NBR_ENNEMI 2

typedef struct ennemi
{ // modélisation d'un ennemi
    int x, y;
    int dir_x;
    int dir_y;
} ennemi;

ennemi enemies[NBR_ENNEMI];

// grille : 1 = mur, 2 = point, 0 = vide
int grille[HAUTEUR_GRILLE][LARGEUR_GRILLE] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 2, 2, 2, 2, 0, 0, 0, 2, 1},
    {1, 2, 1, 1, 1, 2, 1, 1, 2, 1, 1, 2, 1, 1, 1, 2, 2, 2, 2, 1},
    {1, 2, 1, 2, 1, 2, 1, 0, 2, 2, 2, 2, 1, 2, 1, 2, 0, 2, 0, 1},
    {1, 2, 1, 2, 1, 2, 1, 0, 1, 1, 1, 1, 1, 2, 1, 2, 2, 2, 2, 1},
    {1, 2, 2, 0, 0, 2, 2, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 0, 2, 1},
    {1, 2, 0, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 2, 1},
    {1, 2, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 0, 0, 1, 0, 1, 0, 2, 1},
    {1, 2, 2, 0, 1, 0, 1, 0, 2, 2, 2, 0, 1, 0, 1, 0, 2, 2, 2, 1},
    {1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1},
    {1, 2, 2, 0, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 0, 2, 2, 2, 1},
    {1, 2, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 2, 1},
    {1, 2, 2, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
};

int pacman_x = 1; // spawn pacman
int pacman_y = 1;
int score = 0;
int pacman_x_avant;
int pacman_y_avant;
int couleur_ennemi[NBR_ENNEMI] = {0}; // on change entre 0 et 1 à chaque frame pour changer de couleur

ennemi creer_ennemi()
{
    ennemi e;
    int x, y;
    do
    {
        x = rand() % LARGEUR_GRILLE;
        y = rand() % HAUTEUR_GRILLE;
    } while (grille[y][x] == 1 || (x == pacman_x && y == pacman_y));

    e.x = x;
    e.y = y; //coord
    e.dir_x = 0;
    e.dir_y = 0;//dir

    return e;
}

int victoire()
{
    int y;
    int x;
    for (y = 0; y < HAUTEUR_GRILLE; y++)
    {
        for (x = 0; x < LARGEUR_GRILLE; x++)
        {
            if (grille[y][x] == 2)
            {
                return 0; // il reste un point blanc à manger
            }
        }
    }
    return 1; //fini car plus de points blancs
}

void dessine_grille_sdl(SDL_Renderer *renderer)
{
    SDL_Rect r;
    r.w = TAILLE_CASE;
    r.h = TAILLE_CASE;

    for (int y = 0; y < HAUTEUR_GRILLE; y++)
    {
        for (int x = 0; x < LARGEUR_GRILLE; x++)
        {
            int cell = grille[y][x];
            r.x = x * TAILLE_CASE;
            r.y = y * TAILLE_CASE;

            if (cell == 1)
            {
                // on met le fond en bleu
                SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
                SDL_RenderFillRect(renderer, &r);
            }
            else
            {
                // pour le reste (les cases)
                SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
                SDL_RenderFillRect(renderer, &r);

                if (cell == 2)
                {
                    // point à manger en blanc
                    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
                    SDL_Rect point = {r.x + TAILLE_CASE / 3, r.y + TAILLE_CASE / 3, TAILLE_CASE / 3, TAILLE_CASE / 3};
                    SDL_RenderFillRect(renderer, &point);
                }
            }
        }
    }
}

void dessine_pacman(SDL_Renderer *renderer)
{
    SDL_Rect r = {pacman_x * TAILLE_CASE, pacman_y * TAILLE_CASE, TAILLE_CASE, TAILLE_CASE};
    SDL_SetRenderDrawColor(renderer, 255, 20, 147, 255); // rose
    SDL_RenderFillRect(renderer, &r);
}

void dessine_ennemis(SDL_Renderer *renderer)
{
    for (int i = 0; i < NBR_ENNEMI; i++)
    {
        SDL_Rect e = {enemies[i].x * TAILLE_CASE, enemies[i].y * TAILLE_CASE, TAILLE_CASE, TAILLE_CASE};

        if (couleur_ennemi[i] == 0) // 0 pour violet sinon vert
        {
            SDL_SetRenderDrawColor(renderer, 148, 0, 211, 255); // violet
        }

        else
        {
            SDL_SetRenderDrawColor(renderer, 0, 220, 0, 220); // vert
        }

        SDL_RenderFillRect(renderer, &e);
    }
}

int collision_ennemi(int x_avant[NBR_ENNEMI], int y_avant[NBR_ENNEMI])
{
    for (int i = 0; i < NBR_ENNEMI; i++)
    {
        // collision classique
        if (pacman_x == enemies[i].x && pacman_y == enemies[i].y)
            return 1;

        // collision croisée (swap de cases)
        if (pacman_x == x_avant[i] && pacman_y == y_avant[i] &&
            pacman_x_avant == enemies[i].x && pacman_y_avant == enemies[i].y)
            return 1;
    }
    return 0;
}

void deplacer_ennemis(int x_avant[NBR_ENNEMI], int y_avant[NBR_ENNEMI]) // ils ne se déplacent pas intelligement par rapport à pacman
{
    for (int i = 0; i < NBR_ENNEMI; i++)
    {
        x_avant[i] = enemies[i].x;
        y_avant[i] = enemies[i].y; // comme ça on stock avec les params pournotre main
        int directions[4][2] = {
            {0, -1}, // haut
            {0, 1},  // bas
            {-1, 0}, // gauche
            {1, 0}   // droite
        };
        int new_x, new_y;

        do
        { // directions aléatoires
            int d = rand() % 4;
            new_x = enemies[i].x + directions[d][0];
            new_y = enemies[i].y + directions[d][1];
            // boucle tant que la nouvelle position est un mur ou hors grille
        } while (
            new_x < 0 || new_x >= LARGEUR_GRILLE ||
            new_y < 0 || new_y >= HAUTEUR_GRILLE ||
            grille[new_y][new_x] == 1);

        enemies[i].x = new_x;
        enemies[i].y = new_y;
        couleur_ennemi[i] = 1 - couleur_ennemi[i];
    } // avec cet ajout on a pas des situations ou le bot est immobile
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    srand(time(NULL)); // pour nos déplacements aléatoires
    for (int i = 0; i < NBR_ENNEMI; i++)
    {
        enemies[i] = creer_ennemi();
    }
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Pac-Woman", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, LARGEUR_GRILLE * TAILLE_CASE, HAUTEUR_GRILLE * TAILLE_CASE, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC); 

    int running = 1;
    SDL_Event event;

    while (running)
    {
        while (SDL_PollEvent(&event))
        {

            if (event.type == SDL_QUIT)
            {
                running = 0;
            }
            else if (event.type == SDL_KEYDOWN)
            {
                pacman_x_avant = pacman_x;
                pacman_y_avant = pacman_y;
                int new_x = pacman_x;
                int new_y = pacman_y; // on recup les coords de pac-woman

                if (event.key.keysym.sym == SDLK_UP)
                    new_y--;
                else if (event.key.keysym.sym == SDLK_DOWN)
                    new_y++;
                else if (event.key.keysym.sym == SDLK_LEFT)
                    new_x--;
                else if (event.key.keysym.sym == SDLK_RIGHT)
                    new_x++; //touches du clavier

                // verif si case libre/point
                if (new_x >= 0 && new_x < LARGEUR_GRILLE && new_y >= 0 && new_y < HAUTEUR_GRILLE)
                {
                    if (grille[new_y][new_x] != 1)
                    {
                        pacman_x = new_x;
                        pacman_y = new_y;

                        // "manger" le point (on remplace par une case vide)
                        if (grille[new_y][new_x] == 2)
                        {
                            grille[new_y][new_x] = 0;
                            score++;
                            printf("Score: %d\n", score);
                            if (victoire())
                            {
                                printf("Victoire !\n");
                                running = 0; //on s'arrête
                            }
                        }
                        int x_avant[NBR_ENNEMI];
                        int y_avant[NBR_ENNEMI];
                        deplacer_ennemis(x_avant, y_avant);
                        if (collision_ennemi(x_avant, y_avant)) // on a touché un ennemi
                        {
                            printf("Perdu !\n");
                            running = 0; //on s'arrête
                        }
                    }
                }
                SDL_Delay(150); // sinon pacman va trop vite
            }
        }

        // dessin
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        dessine_grille_sdl(renderer);
        dessine_pacman(renderer);
        dessine_ennemis(renderer);

        SDL_RenderPresent(renderer);

        SDL_Delay(50);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;
}