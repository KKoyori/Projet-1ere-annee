#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define NB_BG_IMAGES 7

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
} // simplification pour pas avoir à réécrire a chaque fois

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

int verif_collision(SDL_Rect a, SDL_Rect b)
{
    if (a.x < b.x + b.w && a.x + a.w > b.x && a.y < b.y + b.h && a.y + a.h > b.y)
        return 1;
    return 0;
} // mauvaise hitbox du slime

int main(int argc, char **argv)
{
    if (argc > 1 && strcmp(argv[1], "text") == 0) // mode texte
    {
        int taille = 30;
        int pos = 29;
        int slime_pos = 0;
        int old_pos, old_slime_pos;
        char input[10] = "";
        int i = 0;
        int a_saute;

        while (input[0] != 'e')
        {
            // terrain
            for (i = 0; i < taille; i++)
            {
                if (i == pos)
                    printf("X"); // joueur
                else if (i == slime_pos)
                    printf("o"); // slime
                else
                    printf("-");
            }
            printf("\n");

            // ask user
            printf("Déplacer (q=gauche, d=droite, z=saut, e=exit): ");
            if (!fgets(input, sizeof(input), stdin))
                break;

            old_pos = pos;
            old_slime_pos = slime_pos;
            a_saute = 0;

            // déplacements joueur
            if (input[0] == 'q' && pos > 0)
            {
                pos--;
            }
            else if (input[0] == 'd' && pos < taille - 1)
            {
                pos++;
            }

            else if (input[0] == 'z')
            {
                printf("le personnage saute\n");
                printf("Appuyez sur entrée pour continuer\n");
                fgets(input, sizeof(input), stdin);
                a_saute = 1;
            }

            // déplacements slime
            slime_pos++;
            if (slime_pos >= taille)
                slime_pos = 0;

            // swap = collision
            if (pos == old_slime_pos && slime_pos == old_pos && a_saute == 0)
            {
                system("clear");
                printf("Game-Over !\n");
                return 0;
            }
            if (pos == slime_pos && a_saute == 0)
            {
                system("clear");
                printf("Game-Over !\n");
                return 0;
            }

            system("clear");
        }
    }
    else // mode visuel
    {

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

        SDL_Texture *bg_textures[NB_BG_IMAGES];
        char filename[100];

        SDL_Window *window = SDL_CreateWindow("Animation",
                                              SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                              800, 600,
                                              SDL_WINDOW_SHOWN); // pas redimensionnable
        end_sdl(window != NULL, "Création fenêtre", window, NULL);

        SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
        end_sdl(renderer != NULL, "Création renderer", window, NULL);

        SDL_Texture *sprite_sheet = load_texture_from_image("sprites/Male3.webp", window, renderer);

        for (int i = 0; i < NB_BG_IMAGES; i++)
        {
            snprintf(filename, sizeof(filename), "sprites/parallax/background2/%d.png", i + 1);
            bg_textures[i] = load_texture_from_image(filename, window, renderer);
        }

        int speed_slime = 1;
        int nb_images = 8; // Il y a 8 vignettes dans la ligne du personnage
        float zoom = 2.0;  // zoom, car ces images sont un peu petites
        int offset_x = 32; // Largeur d'une vignette de sprite
        int offset_y = 48; // Hauteur d'une vignette de sprite
        int speed = 8;
        int current_frame;
        SDL_Rect
            source = {0},            // Rectangle définissant la zone totale de la planche
            window_dimensions = {0}, // Rectangle définissant la fenêtre, on n'utilisera que largeur et hauteur
            destination = {0},       // Rectangle définissant où la zone_source doit être déposée dans le renderer
            state = {0};             // Rectangle de la vignette en cours dans la planche

        SDL_GetWindowSize(window, // Récupération des dimensions de la fenêtre
                          &window_dimensions.w,
                          &window_dimensions.h);
        int sol = 450;
        int sprite_x = window_dimensions.w - offset_x * zoom;
        int sprite_y = sol;
        int saut_y = 0;
        int gravite = 2;
        int force_du_saut = -16;

        SDL_bool program_on = SDL_TRUE;
        SDL_Event event;
        int nbframe = 0;
        int en_mouv = 0;
        float background_offset = 0;
        float background_speed = speed / 4.0;

        int bg_width, bg_height;
        SDL_QueryTexture(bg_textures[0], NULL, NULL, &bg_width, &bg_height); // les images ont toutes la même taille
        SDL_RendererFlip flip = SDL_FLIP_NONE;

        // partie slime

        SDL_Texture *slime_texture = load_texture_from_image("sprites/ennemi/slime.png", window, renderer);
        int slime_frame = 0;
        int slime_nb_images = 8; // 8 sprites sur la ligne
        int slime_offset_x = 64;
        int slime_offset_y = 35;
        float slime_zoom = 2.0f;

        int slime_x = -slime_offset_x * slime_zoom;
        int slime_y = sol; // même hauteur que le sol

        SDL_Rect player_rect = {// hitbox joueur
                                destination.x + 10,
                                destination.y + 10,
                                destination.w - 20,
                                destination.h - 10};

        SDL_Rect slime_rect = {// hitbox slime
                               slime_x + 5,
                               slime_y + offset_y * zoom - slime_offset_y * slime_zoom + 2,
                               slime_offset_x * slime_zoom - 10,
                               slime_offset_y * slime_zoom - 5};

        while (program_on)
        {
            while (SDL_PollEvent(&event))
            {
                if (event.type == SDL_QUIT)
                    program_on = SDL_FALSE;
                else if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_RESIZED)
                {
                    window_dimensions.w = event.window.data1;
                    window_dimensions.h = event.window.data2;
                }
            }
            const Uint8 *keystate = SDL_GetKeyboardState(NULL); // plus fluide

            en_mouv = 0;
            // les binds QWERTY
            if (keystate[SDL_SCANCODE_A])
            {
                sprite_x -= speed;
                en_mouv = 1;
                flip = SDL_FLIP_NONE; // il regarde à gauche
            }

            if (keystate[SDL_SCANCODE_D])
            {
                sprite_x += speed;
                en_mouv = 1;
                flip = SDL_FLIP_HORIZONTAL; // vers la droite
            }

            if (keystate[SDL_SCANCODE_SPACE] && sprite_y == sol) // saut
            {
                en_mouv = 1;
                saut_y = force_du_saut;
            }

            sprite_y += saut_y;
            saut_y += gravite;

            if (sprite_y > sol)
            {
                sprite_y = sol;
                saut_y = 0;
            } // empeche de tomber dans le sol apres un saut

            if (sprite_x < 0)
                sprite_x = 0;
            if (sprite_x + offset_x * zoom > window_dimensions.w)
                sprite_x = window_dimensions.w - offset_x * zoom;
            SDL_RenderClear(renderer);

            float scale = (float)window_dimensions.h / bg_height;
            int dest_w = (int)(bg_width * scale);
            int dest_h = window_dimensions.h;
            float layer_speed;

            for (int i = NB_BG_IMAGES-1; i > 1; i--) // pour chaque image du parallax (sauf la 1 et la dernière)
            {
                if (i == 3)
                {                                           
                    layer_speed = 2.5; //piliers
                }
                else if (i == 2)
                {                                           
                    layer_speed = 5; //sol
                }
                else
                {
                    layer_speed = background_speed * (0.1f + 0.9f * (float)(i) / (NB_BG_IMAGES - 1));
                }
                float offset = fmod(background_offset * layer_speed, dest_w);

                SDL_Rect dest1 = {(int)(-offset), 0, dest_w, dest_h};
                SDL_Rect dest2 = {(int)(-offset) + dest_w, 0, dest_w, dest_h};

                SDL_RenderCopy(renderer, bg_textures[i], NULL, &dest1);
                SDL_RenderCopy(renderer, bg_textures[i], NULL, &dest2);
                
            }

            background_offset += 1.0f; // vitesse globale

            current_frame = en_mouv ? (nbframe % nb_images) : 0; // verif si mouv
            state.x = current_frame * offset_x;
            state.y = 3 * offset_y;
            state.w = offset_x;
            state.h = offset_y;

            destination.x = sprite_x;
            destination.y = sprite_y + 0.5;
            destination.w = offset_x * zoom; // Largeur du sprite à l'écran
            destination.h = offset_y * zoom;

            SDL_RenderCopyEx(renderer, sprite_sheet, &state, &destination, 0, NULL, flip);

            slime_frame = (nbframe / 6) % slime_nb_images; // anim plus lente
            SDL_Rect slime_state = {
                slime_frame * slime_offset_x,
                4 * slime_offset_y, // dernière ligne du png
                slime_offset_x,
                slime_offset_y};

            SDL_Rect slime_dest = {
                slime_x,
                slime_y + offset_y * zoom - slime_offset_y * slime_zoom, // aligné au sol
                slime_offset_x * slime_zoom,
                slime_offset_y * slime_zoom};

            slime_x += 2 + speed_slime; // Vitesse du slime
            if (slime_x > window_dimensions.w)
            {
                slime_x = -slime_dest.w;
                speed_slime += 3; // permet de le faire aller plus vite pour augmenter la difficulté
            }

            SDL_RenderCopyEx(renderer, slime_texture, &slime_state, &slime_dest, 0, NULL, SDL_FLIP_HORIZONTAL); // je flip pour qu'il aille du bon côté

            // hitbox du joueur (ajusté)
            player_rect.x = destination.x + 10;
            player_rect.y = destination.y;
            player_rect.w = destination.w - 20;
            player_rect.h = destination.h - 10;

            // hitbox du slime (très ajusté)
            slime_rect.x = slime_x + 40;
            slime_rect.y = slime_y + offset_y * zoom - slime_offset_y * slime_zoom + 30;
            slime_rect.w = slime_offset_x * slime_zoom - 80;
            slime_rect.h = slime_offset_y * slime_zoom - 20;

            if (verif_collision(player_rect, slime_rect))
            {
                printf("Game Over !\n");
                program_on = SDL_FALSE; // stoppe la boucle de jeu
            }
            // debug
            // SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            // SDL_RenderDrawRect(renderer, &player_rect);

            // SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
            // SDL_RenderDrawRect(renderer, &slime_rect);

            // SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

            SDL_RenderPresent(renderer);

            SDL_Delay(30);

            nbframe++; // fait bouger le slime

            // sprite_x -= speed; pour que le perso bouge tout seul
            // if (sprite_x + destination.w < 0)
            //   sprite_x = window_dimensions.w;
        }

        SDL_DestroyTexture(sprite_sheet); // destroy le perso
        SDL_DestroyRenderer(renderer);
        for (int i = 0; i < NB_BG_IMAGES; i++) // destroy le background
        {
            SDL_DestroyTexture(bg_textures[i]); // chaque partie du parallax
        }
        SDL_DestroyWindow(window);
        SDL_DestroyTexture(slime_texture); // destroy le slime
        IMG_Quit();
        SDL_Quit();
        return EXIT_SUCCESS;
    }
    return 0;
}