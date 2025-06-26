#include "laby_jouer.h"
#include <math.h> /* pour sqrtf */

/* ==== 1)  VARIABLES GLOBALES – DÉFINITIONS UNIQUES ====================== */
Coin coins[NUM_COINS];

int pickup_px[NUM_COINS] = {0};
int pickup_py[NUM_COINS] = {0};
int pickup_frame[NUM_COINS] = {0};
int pickup_active[NUM_COINS] = {0};

int coins_collected = 0;

int attaque_en_cours = 0;
uint32_t debut_attaque = 0;
int atk_dx = 1, atk_dy = 0;
double atk_angle = 0.0;
SDL_RendererFlip atk_flip = SDL_FLIP_NONE;

float bird_x = 0, bird_y = 0;
float bird_dx = 0, bird_dy = 0;
int bird_node = 0, bird_flying = 0;
int bird_current_frame = 0, bird_direction = 0;
uint32_t bird_last_frame_time = 0;
int bird_landed = 1;
uint32_t bird_disappear_time = 0, bird_land_time = 0;
int bird_waiting_respawn = 0;
const Uint32 PICKUP_DELAY = 80;

SDL_Texture *charger_textures(SDL_Renderer *renderer, const char *filename)
{
    SDL_Surface *surface = IMG_Load(filename);
    if (!surface)
    {
        printf("Erreur chargement %s: %s\n", filename, IMG_GetError());
        exit(1);
    }
    SDL_Texture *tileset = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    return tileset;
}

SDL_Color get_gradient_color(int value, int max)
{
    SDL_Color color;
    if (max == 0)
    {
        color.r = 0;
        color.g = 255;
        color.b = 0; // Full green
    }
    else
    {
        float ratio = (float)value / max;
        color.r = (Uint8)(255 * ratio);       // Va de 0 à 255
        color.g = (Uint8)(255 * (1 - ratio)); // Va de 255 à 0
        color.b = 0;
    }
    color.a = 255;
    return color;
}

void afficher_nuage(SDL_Renderer *renderer, SDL_Texture *texture,
                    int frame, const Cloud *nuage)
{
    // la frame correspond à la ligne verticale
    SDL_SetTextureAlphaMod(texture, 180);

    SDL_Rect src = {
        0,                    // colonne 0
        frame * CLOUD_HEIGHT, // ligne verticale selon frame
        CLOUD_WIDTH,
        CLOUD_HEIGHT};

    int width = CLOUD_WIDTH * CLOUD_SCALE;
    int height = CLOUD_HEIGHT * CLOUD_SCALE;

    int offset_x = (TILE_SIZE - width) / 2;
    int offset_y = (TILE_SIZE - height) / 2;

    SDL_Rect dst = {
        (int)(nuage->cloud_x) + offset_x,
        nuage->cloud_y * TILE_SIZE + offset_y,
        width,
        height};

    SDL_RenderCopy(renderer, texture, &src, &dst);
}

void update_nuage(Cloud *nuage, float delta_time, int screen_width_pixels)
{
    nuage->cloud_x += nuage->cloud_speed * delta_time * 100; // multiplier par 100 pour vitesse visible
    if (nuage->cloud_x > screen_width_pixels)
    {
        nuage->cloud_x = -CLOUD_WIDTH * CLOUD_SCALE;
        nuage->cloud_y = rand() % HEIGHT; // revient dans l'écran
    }
}

void afficher_joueur(SDL_Renderer *renderer, SDL_Texture *texture,
                     float x, float y, int frame, int orientation)
{
    SDL_Rect src = {frame * FRAME_WIDTH, 0, FRAME_WIDTH, FRAME_HEIGHT};

    /* centre le sprite réduit dans la case */
    int offset = (TILE_SIZE - PLAYER_SIZE) / 2;
    SDL_Rect dst = {(int)x + offset, (int)y + offset,
                    PLAYER_SIZE, PLAYER_SIZE};

    SDL_RendererFlip flip = (orientation == -1)
                                ? SDL_FLIP_HORIZONTAL
                                : SDL_FLIP_NONE;

    SDL_RenderCopyEx(renderer, texture, &src, &dst, 0, NULL, flip);
}

void start_attack(int dx, int dy, Uint32 now)
{
    attaque_en_cours = 1;
    debut_attaque = now;
    atk_dx = dx;
    atk_dy = dy;

    /* angle + flip pour orienter le même sprite */
    if (dx == 1 && dy == 0)
    {
        atk_angle = 0;
        atk_flip = SDL_FLIP_NONE;
    } /* droite */
    else if (dx == -1 && dy == 0)
    {
        atk_angle = 0;
        atk_flip = SDL_FLIP_HORIZONTAL;
    } /* gauche */
    else if (dx == 0 && dy == -1)
    {
        atk_angle = -90;
        atk_flip = SDL_FLIP_NONE;
    } /* haut   */
    else if (dx == 0 && dy == 1)
    {
        atk_angle = 90;
        atk_flip = SDL_FLIP_NONE;
    } /* bas    */
}

void init_bird_position()
{
    int border = rand() % 4;
    switch (border)
    {
    case 0:
        bird_x = 0;
        bird_y = (rand() % HEIGHT) * TILE_SIZE; // random case, puis * taille case
        break;
    case 1:
        bird_x = (WIDTH - 1) * TILE_SIZE;
        bird_y = (rand() % HEIGHT) * TILE_SIZE;
        break;
    case 2:
        bird_x = (rand() % WIDTH) * TILE_SIZE;
        bird_y = 0;
        break;
    case 3:
        bird_x = (rand() % WIDTH) * TILE_SIZE;
        bird_y = (HEIGHT - 1) * TILE_SIZE;
        break;
    }

    int case_x = bird_x / TILE_SIZE;
    int case_y = bird_y / TILE_SIZE;
    bird_node = case_y * WIDTH + case_x;

    bird_dx = 0;
    bird_dy = 0;
    bird_flying = 0;
    bird_current_frame = 0;
    bird_last_frame_time = SDL_GetTicks();
}

void bird_fly_to_random_point()
{
    int dest_x = (rand() % WIDTH) * TILE_SIZE; // générer coordonnée alignée à la grille
    int dest_y = (rand() % HEIGHT) * TILE_SIZE;

    float dx = dest_x - bird_x;
    float dy = dest_y - bird_y;
    float distance = sqrtf(dx * dx + dy * dy);

    bird_dx = dx / distance * BIRD_SPEED;
    bird_dy = dy / distance * BIRD_SPEED;

    // Conversion pixels -> cases
    int case_x = bird_x / TILE_SIZE;
    int case_y = bird_y / TILE_SIZE;
    bird_node = case_y * WIDTH + case_x;

    bird_flying = 1;

    // Déterminer direction de vol
    float angle = fabsf(dx) / (fabsf(dy) + 0.0001f); // éviter div par zéro
    if (angle < 0.5f)
        bird_direction = 0; // vertical
    else if (angle > 2.0f)
        bird_direction = 1; // horizontal
    else
        bird_direction = 2; // diagonal
}

void afficher_bird(SDL_Renderer *renderer, SDL_Texture *texture)
{
    Uint32 current_time = SDL_GetTicks();
    if (current_time - bird_last_frame_time > BIRD_ANIM_SPEED)
    {
        bird_current_frame = (bird_current_frame + 1) % BIRD_FRAME_COUNT;
        bird_last_frame_time = current_time;
    }

    // Ligne à utiliser : 0 si posé, 1 si en vol
    int anim_row = bird_flying ? 1 : 0;

    SDL_Rect src = {
        bird_current_frame * BIRD_FRAME_WIDTH,
        anim_row * BIRD_FRAME_HEIGHT,
        BIRD_FRAME_WIDTH,
        BIRD_FRAME_HEIGHT};
    // taille affiché
    int display_width = TILE_SIZE * 0.4;
    int display_height = TILE_SIZE * 0.4;

    SDL_Rect dest = {
        (int)(bird_x + TILE_SIZE / 2 - display_width / 2), // Centrage
        (int)(bird_y + TILE_SIZE / 2 - display_height / 2),
        display_width,
        display_height};

    // flip selon pos
    SDL_RendererFlip flip = SDL_FLIP_NONE;
    if (bird_flying && bird_dx > 0)
    {
        flip = SDL_FLIP_HORIZONTAL;
    }

    SDL_RenderCopyEx(renderer, texture, &src, &dest, 0, NULL, flip);
}

void afficher_fantome(SDL_Renderer *r, SDL_Texture *tex,
                      int frame, float px, float py)
{
    // On limite frame dans [0..7]
    frame = frame % NB_FRAMES;

    SDL_Rect src = {
        frame * FANTOME_WIDTH,
        3 * FANTOME_HEIGHT, // choix sprite
        FANTOME_WIDTH,
        FANTOME_HEIGHT};

    SDL_FRect dst = {
        px + (TILE_SIZE - FANTOME_WIDTH * FANTOME_SCALE) / 2.f,
        py + (TILE_SIZE - FANTOME_HEIGHT * FANTOME_SCALE) / 2.f,
        FANTOME_WIDTH * FANTOME_SCALE,
        FANTOME_HEIGHT * FANTOME_SCALE};

    SDL_RenderCopyF(r, tex, &src, &dst);
}

void afficher_gobelin(SDL_Renderer *r, SDL_Texture *tex,
                      int frame, float px, float py)
{
    // On limite frame dans [0..7]
    frame = frame % NB_FRAMES_GOBELIN;

    SDL_Rect src = {
        frame * GOBELIN_WIDTH,
        3 * GOBELIN_HEIGHT, // choix sprite
        GOBELIN_WIDTH,
        GOBELIN_HEIGHT};

    SDL_FRect dst = {
        px + (TILE_SIZE - GOBELIN_WIDTH * GOBELIN_SCALE) / 2.f,
        py + (TILE_SIZE - GOBELIN_HEIGHT * GOBELIN_SCALE) / 2.f,
        GOBELIN_WIDTH * GOBELIN_SCALE,
        GOBELIN_HEIGHT * GOBELIN_SCALE};

    SDL_RenderCopyF(r, tex, &src, &dst);
}

void afficher_ecran_victoire(SDL_Renderer *renderer, TTF_Font *font)
{
    if (!font)
    {
        SDL_Log("Erreur : police non chargée !");
        return;
    }

    int w = 800;
    int h = 800;

    // Nettoyer l'écran
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // Créer le texte
    SDL_Color couleur_texte = {255, 215, 0, 255};
    SDL_Surface *surface_texte = TTF_RenderText_Solid(font, "VICTOIRE !", couleur_texte);
    if (!surface_texte)
    {
        SDL_Log("Erreur surface texte : %s", TTF_GetError());
        return;
    }

    printf("Texte dimensions : %d x %d\n", surface_texte->w, surface_texte->h); // debug

    SDL_Texture *texture_texte = SDL_CreateTextureFromSurface(renderer, surface_texte);
    if (!texture_texte)
    {
        SDL_Log("Erreur texture texte : %s", SDL_GetError());
        SDL_FreeSurface(surface_texte);
        return;
    }

    // Centrage
    SDL_Rect dest;
    dest.w = surface_texte->w;
    dest.h = surface_texte->h;
    dest.x = w / 2;
    dest.y = h / 2 + 250;

    SDL_RenderCopy(renderer, texture_texte, NULL, &dest);
    SDL_RenderPresent(renderer);

    SDL_FreeSurface(surface_texte);
    SDL_DestroyTexture(texture_texte);
}

void afficher_ecran_defaite(SDL_Renderer *renderer, TTF_Font *font)
{
    if (!font)
    {
        SDL_Log("Erreur : police non chargée !");
        return;
    }

    int w = 800;
    int h = 800;

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // fond noir
    SDL_RenderClear(renderer);

    SDL_Color couleur_texte = {255, 0, 0, 255}; // rouge
    SDL_Surface *surface_texte = TTF_RenderText_Solid(font, "DEFAITE !", couleur_texte);
    if (!surface_texte)
    {
        SDL_Log("Erreur surface texte : %s", TTF_GetError());
        return;
    }

    SDL_Texture *texture_texte = SDL_CreateTextureFromSurface(renderer, surface_texte);
    if (!texture_texte)
    {
        SDL_Log("Erreur texture texte : %s", SDL_GetError());
        SDL_FreeSurface(surface_texte);
        return;
    }

    SDL_Rect dest;
    dest.w = surface_texte->w;
    dest.h = surface_texte->h;
    dest.x = w / 2;
    dest.y = h / 2 + 250;

    SDL_RenderCopy(renderer, texture_texte, NULL, &dest);
    SDL_RenderPresent(renderer);

    SDL_FreeSurface(surface_texte);
    SDL_DestroyTexture(texture_texte);
}