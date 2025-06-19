#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Définition des constantes
#define SCREEN_WIDTH 550
#define SCREEN_HEIGHT 300
#define FRAME_WIDTH 128
#define FRAME_HEIGHT 128
#define NUM_FRAMES 8
#define SPRITE_SCALE 1
#define SPEED 2
#define FRAME_DELAY 50
#define ATTACK_FRAMES 3
#define ATTACK_FRAME_DELAY 100
#define NUM_LAYERS 5

// txt:
#define S_HEIGHT 20
#define S_WIDTH 50
#define WORLD_WIDTH 100

// Structure pour représenter une couche de parallaxe
typedef struct {
  SDL_Texture *texture;
  float speed;
  float offset;
} Layer;

// Structure pour représenter le personnage
typedef struct {
  SDL_Texture *idle_texture;
  SDL_Texture *walk_texture;
  SDL_Texture *attack_textures[ATTACK_FRAMES];
  SDL_Rect src_rect;
  SDL_Rect dst_rect;
  int frame;
  int attack_frame;
  Uint32 last_frame_time;
  Uint32 last_attack_time;
  bool flip;
  bool walking;
  bool attacking;
} Character;

// Fonction pour charger une texture à partir d'un fichier
SDL_Texture *load_texture(const char *path, SDL_Renderer *renderer) {
  SDL_Surface *surface = IMG_Load(path);
  if (!surface) {
    SDL_Log("IMG_Load Error for %s: %s", path, IMG_GetError());
    return NULL;
  }
  SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
  SDL_FreeSurface(surface);
  return texture;
}

// Initialiser le personnage
void init_character(Character *character, SDL_Renderer *renderer) {
  character->idle_texture = load_texture("perso/Idle.png", renderer);
  character->walk_texture = load_texture("perso/Walk.png", renderer);
  character->attack_textures[0] = load_texture("perso/Attack_1.png", renderer);
  character->attack_textures[1] = load_texture("perso/Attack_2.png", renderer);
  character->attack_textures[2] = load_texture("perso/Attack_3.png", renderer);

  character->src_rect = (SDL_Rect){0, 0, FRAME_WIDTH, FRAME_HEIGHT};
  character->dst_rect =
      (SDL_Rect){SCREEN_WIDTH / 2 - (FRAME_WIDTH * SPRITE_SCALE) / 2,
                 SCREEN_HEIGHT - FRAME_HEIGHT * SPRITE_SCALE,
                 FRAME_WIDTH * SPRITE_SCALE, FRAME_HEIGHT * SPRITE_SCALE};

  character->frame = 0;
  character->attack_frame = 0;
  character->last_frame_time = SDL_GetTicks();
  character->last_attack_time = SDL_GetTicks();
  character->flip = false;
  character->walking = false;
  character->attacking = false;
}

// Mettre à jour l'état du personnage
void update_character(Character *character, const Uint8 *keystates) {
  character->walking = false;
  // float direction = 0;

  if (!character->attacking) {
    if (keystates[SDL_SCANCODE_LEFT]) {
      // direction = -1;
      character->flip = true;
      character->walking = true;
      // character->dst_rect.x += direction * SPEED;
    } else if (keystates[SDL_SCANCODE_RIGHT]) {
      // direction = 1;
      character->flip = false;
      character->walking = true;
      // character->dst_rect.x += direction * SPEED;
    }
  }

  Uint32 current_time = SDL_GetTicks();

  if (character->walking &&
      current_time > character->last_frame_time + FRAME_DELAY) {
    character->frame = (character->frame + 1) % NUM_FRAMES;
    character->last_frame_time = current_time;
  }

  if (character->attacking &&
      current_time > character->last_attack_time + ATTACK_FRAME_DELAY) {
    character->attack_frame++;
    if (character->attack_frame >= ATTACK_FRAMES) {
      character->attacking = false;
      character->attack_frame = 0;
    }
    character->last_attack_time = current_time;
  }
}

// Rendre le personnage
void render_character(Character *character, SDL_Renderer *renderer) {
  if (character->attacking) {
    character->src_rect.x = character->attack_frame * FRAME_WIDTH;
    SDL_RenderCopyEx(renderer,
                     character->attack_textures[character->attack_frame],
                     &character->src_rect, &character->dst_rect, 0, NULL,
                     character->flip ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
  } else {
    character->src_rect.x = character->frame * FRAME_WIDTH;
    SDL_Texture *current_texture =
        character->walking ? character->walk_texture : character->idle_texture;
    SDL_RenderCopyEx(renderer, current_texture, &character->src_rect,
                     &character->dst_rect, 0, NULL,
                     character->flip ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
  }
}

// Nettoyer les ressources du personnage
void cleanup_character(Character *character) {
  SDL_DestroyTexture(character->idle_texture);
  SDL_DestroyTexture(character->walk_texture);
  for (int i = 0; i < ATTACK_FRAMES; i++) {
    SDL_DestroyTexture(character->attack_textures[i]);
  }
}

// Initialiser les couches de parallaxe
void init_layers(Layer layers[], SDL_Renderer *renderer) {
  char bg_path[20];
  for (int i = 0; i < NUM_LAYERS; i++) {
    snprintf(bg_path, sizeof(bg_path), "bg/%d.png", i + 1);
    layers[i].texture = load_texture(bg_path, renderer);
    layers[i].speed = 0.1f * (i + 1); // Vitesse distincte pour chaque couche
    layers[i].offset = 0;
  }
}

// Mettre à jour les couches de parallaxe
void update_layers(Layer layers[], float direction) {
  for (int i = 0; i < NUM_LAYERS; i++) {
    layers[i].offset += direction * layers[i].speed;
    int tex_width;
    SDL_QueryTexture(layers[i].texture, NULL, NULL, &tex_width, NULL);
    if (layers[i].offset >= tex_width)
      layers[i].offset -= tex_width;
    if (layers[i].offset <= -tex_width)
      layers[i].offset += tex_width;
  }
}

// Rendre les couches de parallaxe
void render_layers(Layer layers[], SDL_Renderer *renderer) {
  for (int i = 0; i < NUM_LAYERS; i++) {
    int tex_width, tex_height;
    SDL_QueryTexture(layers[i].texture, NULL, NULL, &tex_width, &tex_height);

    int num_repeats = (SCREEN_WIDTH / tex_width) + 2;

    for (int j = -1; j <= num_repeats; j++) {
      SDL_Rect dest_rect = {(int)layers[i].offset + j * tex_width,
                            SCREEN_HEIGHT - tex_height, tex_width, tex_height};
      SDL_RenderCopy(renderer, layers[i].texture, NULL, &dest_rect);
    }
  }
}

// Nettoyer les ressources des couches de parallaxe
void cleanup_layers(Layer layers[]) {
  for (int i = 0; i < NUM_LAYERS; i++) {
    SDL_DestroyTexture(layers[i].texture);
  }
}

///////////// TEXTUEL /////////////////////

// Fonction pour initialiser le monde avec des immeubles en ASCII void
void init_ascii_buildings(char world[S_HEIGHT][WORLD_WIDTH]) {
  // Remplir le tableau avec des espaces vides
  for (int i = 0; i < S_HEIGHT; i++) {
    for (int j = 0; j < WORLD_WIDTH; j++) {
      world[i][j] = ' ';
    }
  }

  // Ajouter des étoiles dans le ciel
  int num_stars = 15; // Nombre d'étoiles aléatoires
  for (int s = 0; s < num_stars; s++) {
    int x = rand() % WORLD_WIDTH;
    int y =
        rand() % (S_HEIGHT / 3); // Placer les étoiles dans le tiers supérieur
    world[y][x] = '*';
  }

  // Générer les immeubles
  for (int i = 0; i < WORLD_WIDTH;
       i += 10) {                 // Créer un immeuble tous les 10 caractères
    int height = 5 + rand() % 10; // Hauteur aléatoire entre 5 et 15
    int width = 4 + rand() % 3;   // Largeur aléatoire entre 4 et 6

    // Générer le toit
    for (int w = 0; w < width && i + w < WORLD_WIDTH; w++) {
      world[S_HEIGHT - height][i + w] = '=';
    }

    // Générer les murs
    for (int h = 1; h < height; h++) {
      for (int w = 0; w < width && i + w < WORLD_WIDTH; w++) {
        world[S_HEIGHT - height + h][i + w] = '|';
      }
    }
  }
}

// Fonction pour afficher le monde dans une fenêtre défilante
void render_ascii_world(char world[S_HEIGHT][WORLD_WIDTH], int viewport_start,
                        bool attacking) {
  for (int i = 0; i < S_HEIGHT - 1; i++) { // Afficher le paysage
    for (int j = 0; j < S_WIDTH; j++) {
      putchar(world[i][(viewport_start + j) % WORLD_WIDTH]);
    }
    putchar('\n');
  }

  // Afficher le joueur au bas de l'écran
  for (int j = 0; j < S_WIDTH; j++) {
    if (j == S_WIDTH / 2) {
      putchar(attacking ? 'X' : '+'); // X représente le joueur attaquant
    } else {
      putchar(' ');
    }
  }
  putchar('\n');

  if (attacking) {
    printf("Le joueur attaque !\n");
  }
}

int main() {
  int text = 1; // si text == 1, on passe en mode textuel
  if (text == 1) {
    srand(time(NULL)); // Initialiser le générateur aléatoire

    char world[S_HEIGHT][WORLD_WIDTH];
    init_ascii_buildings(world);

    int viewport_start = 0; // Position initiale de la fenêtre sur le monde
    bool running = true;
    bool attacking = false;

    printf("Bienvenue dans le jeu ASCII avec des immeubles et des étoiles !\n");
    printf(
        "Commandes : 'q' pour gauche, 'd' pour droite, 'f' pour attaquer, 'e' "
        "pour quitter.\n\n");

    while (running) {
      system(
          "clear"); // Efface l'écran (sous UNIX ; utilisez `cls` sous Windows)
      render_ascii_world(world, viewport_start, attacking);
      attacking = false; // Réinitialiser l'état d'attaque après chaque rendu

      printf("Entrez une commande : ");
      char command;
      scanf(" %c", &command); // Lire une commande de l'utilisateur

      switch (command) {
      case 'q': // Aller à gauche
        viewport_start = (viewport_start - 1 + WORLD_WIDTH) % WORLD_WIDTH;
        break;
      case 'd': // Aller à droite
        viewport_start = (viewport_start + 1) % WORLD_WIDTH;
        break;
      case 'f': // Joueur attaque
        attacking = true;
        break;
      case 'e': // Quitter le jeu
        running = false;
        break;
      default:
        printf("Commande invalide. Essayez encore.\n");
      }
    }

    printf("Merci d'avoir joué !\n");
    return 0;
  }
  SDL_Init(SDL_INIT_VIDEO);
  IMG_Init(IMG_INIT_PNG);

  SDL_Window *window = SDL_CreateWindow(
      "Character and Parallax Demo", SDL_WINDOWPOS_CENTERED,
      SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);

  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  Character character;
  init_character(&character, renderer);

  Layer layers[NUM_LAYERS];
  init_layers(layers, renderer);

  bool running = true;
  while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = false;
      }
      if (event.type == SDL_KEYDOWN) {
        if (event.key.keysym.sym == SDLK_ESCAPE) {
          running = false;
        }
        if (event.key.keysym.sym == SDLK_SPACE && !character.attacking) {
          character.attacking = true;
          character.attack_frame = 0;
          character.last_attack_time = SDL_GetTicks();
        }
      }
    }

    const Uint8 *keystates = SDL_GetKeyboardState(NULL);
    float direction = 0;
    if (keystates[SDL_SCANCODE_LEFT]) {
      direction = 1;
    } else if (keystates[SDL_SCANCODE_RIGHT]) {
      direction = -1;
    }

    update_layers(layers, direction);
    update_character(&character, keystates);

    SDL_RenderClear(renderer);
    render_layers(layers, renderer);
    render_character(&character, renderer);
    SDL_RenderPresent(renderer);
    SDL_Delay(10);
  }

  cleanup_character(&character);
  cleanup_layers(layers);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  IMG_Quit();
  SDL_Quit();

  return 0;
}
