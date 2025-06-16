#include <SDL2/SDL.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int x, y;
  int dx, dy;
  int radius;
  int r, g, b;
} Ball;

typedef struct {
  SDL_Rect rect;
  int x, y;
} joueur;

typedef struct {
  SDL_Rect rect;
  int active; // 1 si active, 0 sinon
} Brick;

/*********************************************************************************************************************/
/*                              Programme d'exemple de création de rendu +
 * dessin                                    */
/*********************************************************************************************************************/
void end_sdl(char ok,                  // fin normale : ok = 0 ; anormale ok = 1
             char const *msg,          // message à afficher
             SDL_Window *window,       // fenêtre à fermer
             SDL_Renderer *renderer) { // renderer à fermer
  char msg_formated[255];
  int l;

  if (!ok) { // Affichage de ce qui ne va pas
    strncpy(msg_formated, msg, 250);
    l = strlen(msg_formated);
    strcpy(msg_formated + l, " : %s\n");

    SDL_Log(msg_formated, SDL_GetError());
  }

  if (renderer != NULL) { // Destruction si nécessaire du renderer
    SDL_DestroyRenderer(
        renderer); // Attention : on suppose que les NULL sont maintenus !!
    renderer = NULL;
  }
  if (window != NULL) { // Destruction si nécessaire de la fenêtre
    SDL_DestroyWindow(
        window); // Attention : on suppose que les NULL sont maintenus !!
    window = NULL;
  }

  SDL_Quit();

  if (!ok) { // On quitte si cela ne va pas
    exit(EXIT_FAILURE);
  }
}

void draw_bricks(SDL_Renderer *renderer, Brick *bricks, int brick_count) {
  SDL_SetRenderDrawColor(renderer, 139, 69,
                         19,   // mode Red, Green, Blue (tous dans 0..255)
                         255); // 0 = transparent ; 255 = opaque

  for (int i = 0; i < brick_count; i++) {
    if (bricks[i].active) {
      SDL_RenderFillRect(renderer, &bricks[i].rect);
    }
  }
}

void draw_player(SDL_Renderer *renderer, joueur *j) {
  SDL_SetRenderDrawColor(renderer, 255, 165, 0, 255);
  SDL_RenderFillRect(renderer, &j->rect);
}

void draw_balle(SDL_Renderer *renderer, Ball *ball) {
  SDL_SetRenderDrawColor(renderer, ball->r, ball->g, ball->b, 255);
  for (int w = 0; w < ball->radius * 2; w++) {
    for (int h = 0; h < ball->radius * 2; h++) {
      int dx = ball->radius - w;
      int dy = ball->radius - h;
      if ((dx * dx + dy * dy) <= (ball->radius * ball->radius)) {
        SDL_RenderDrawPoint(renderer, ball->x + dx, ball->y + dy);
      }
    }
  }
}

void change_ball_color(Ball *ball) {
  ball->r = rand() % 256;
  ball->g = rand() % 256;
  ball->b = rand() % 256;
}

void move_ball(Ball *ball, int screen_w, int screen_h) {
  ball->x += ball->dx;
  ball->y += ball->dy;

  if (ball->x - ball->radius < 0 || ball->x + ball->radius > screen_w) {
    ball->dx = -ball->dx;
  }
  if (ball->y - ball->radius < 0) {
    ball->dy = -ball->dy;
  }
  if (ball->y + ball->radius > screen_h) {
    ball->x = screen_w / 2;
    ball->y = screen_h / 2;
    ball->dx = -ball->dx;
    // ball->dy = -ball->dy; //mettre uniquement cette ligne si pas de joueur
  }
}

void move_player(joueur *j, int screen_w, int direction) {
  if (direction == 0) { // on veut aller à gauche
    if (j->rect.x - 10 < 0) {
      j->rect.x = 0;
    } else {
      j->rect.x -= 10;
    }

  } else { // on veut aller à droite
    if (j->rect.x + j->rect.w + 10 > screen_w) {
      j->rect.x = screen_w - j->rect.w;
    } else {
      j->rect.x += 10;
    }
  }
}

int check_collision_bricks(Ball *ball, Brick *brick) {
  if (!brick->active) {
    return 0;
  }
  int ball_left = ball->x - ball->radius;
  int ball_right = ball->x + ball->radius;
  int ball_top = ball->y - ball->radius;
  int ball_bottom = ball->y + ball->radius;

  int brick_left = brick->rect.x;
  int brick_right = brick->rect.x + brick->rect.w;
  int brick_top = brick->rect.y;
  int brick_bottom = brick->rect.y + brick->rect.h;

  if (ball_right >= brick_left && ball_left <= brick_right &&
      ball_bottom >= brick_top && ball_top <= brick_bottom) {
    return 1;
  }
  return 0;
}

void gerer_collisions_bricks(Ball *ball, Brick *bricks, int brick_count) {
  for (int i = 0; i < brick_count; i++) {
    if (check_collision_bricks(ball, &bricks[i])) {
      bricks[i].active = 0;
      ball->dy = -ball->dy;
      change_ball_color(ball);
      break;
    }
  }
}

void check_collision_player(Ball *ball, joueur *j) {
  int ball_left = ball->x - ball->radius;
  int ball_right = ball->x + ball->radius;
  int ball_top = ball->y - ball->radius;
  int ball_bottom = ball->y + ball->radius;

  int j_left = j->rect.x;
  int j_right = j->rect.x + j->rect.w;
  int j_top = j->rect.y;
  int j_bottom = j->rect.y + j->rect.h;

  if (ball_right >= j_left && ball_left <= j_right && ball_bottom >= j_top &&
      ball_top <= j_bottom) {
    ball->dy = -ball->dy;
    change_ball_color(ball);
  }
}

int main(int argc, char **argv) {
  (void)argc;
  (void)argv;

  SDL_Window *window = NULL;
  SDL_Renderer *renderer = NULL;

  SDL_DisplayMode screen;

  /*********************************************************************************************************************/
  /*                         Initialisation de la SDL  + gestion de l'échec
   * possible                                   */
  if (SDL_Init(SDL_INIT_VIDEO) != 0)
    end_sdl(0, "ERROR SDL INIT", window, renderer);

  SDL_GetCurrentDisplayMode(0, &screen);
  printf("Résolution écran\n\tw : %d\n\th : %d\n", screen.w, screen.h);

  /* Création de la fenêtre */
  window = SDL_CreateWindow("Jeu de casse-briques", SDL_WINDOWPOS_CENTERED,
                            SDL_WINDOWPOS_CENTERED, screen.w * 0.66,
                            screen.h * 0.66, SDL_WINDOW_OPENGL);
  if (window == NULL)
    end_sdl(0, "ERROR WINDOW CREATION", window, renderer);

  /* Création du renderer */
  renderer = SDL_CreateRenderer(
      window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
  if (renderer == NULL)
    end_sdl(0, "ERROR RENDERER CREATION", window, renderer);

  int screen_w = screen.w * 0.66;
  int screen_h = screen.h * 0.66;

  Ball ball = {screen_w / 2, screen_h / 2, 5, 5, 10, 255, 255, 255};

  // création du joueur
  joueur j;
  j.rect.x = screen_w / 2 - 75;
  j.rect.y = screen_h - 25;
  j.rect.w = 200;
  j.rect.h = 25;

  // Création des briques :
  int brick_rows = 2;
  int brick_cols = 9;
  int brick_width = 100;
  int brick_height = 50;
  Brick bricks[brick_rows * brick_cols];
  int brick_count = 0;

  for (int i = 0; i < brick_rows; i++) {
    for (int j = 0; j < brick_cols; j++) {
      bricks[brick_count].rect.x = 50 + j * (brick_width + 30);
      bricks[brick_count].rect.y = 50 + i * (brick_height * 1.5 + 10);
      bricks[brick_count].rect.w = brick_width;
      bricks[brick_count].rect.h = brick_height;
      bricks[brick_count].active = 1;
      brick_count++;
    }
  }

  /*********************************************************************************************************************/
  /*                                     On dessine dans le renderer */
  /*********************************************************************************************************************/
  /*             Cette partie pourrait avantageusement être remplacée par la
   * boucle évènementielle                     */
  /*draw_decor(renderer, screen_w,
             screen_h);        // appel de la fonction qui crée l'image
  SDL_RenderPresent(renderer); // affichage*/

  SDL_bool running = SDL_TRUE;

  while (running) {

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      /*int x, y;
      SDL_GetWindowPosition(window, &x,
                            &y); // on récupère les coordonnées de la fenêtre
      SDL_DisplayMode mode;
      if (SDL_GetCurrentDisplayMode(0, &mode) != 0) {
        printf("Erreur lors de la récupération des dimensions de l'écran : "
               "%s\n",
               SDL_GetError());
      }
      int c, v;
      SDL_GetWindowSize(window, &c, &v);*/
      switch (event.type) {
      case SDL_QUIT:
        running = SDL_FALSE;
        break;

      case SDL_KEYDOWN:
        if (event.key.keysym.sym == SDLK_e) {
          running = SDL_FALSE;
        } /* else if (event.key.keysym.sym == SDLK_q) {
           move_player(&j, screen_w, 0);
         } else if (event.key.keysym.sym == SDLK_d) {
           move_player(&j, screen_w, 1);
         }*/
      }
    }

    const Uint8 *keystates = SDL_GetKeyboardState(NULL);
    if (keystates[SDL_SCANCODE_LEFT]) {
      move_player(&j, screen_w, 0);
    }
    if (keystates[SDL_SCANCODE_RIGHT]) {
      move_player(&j, screen_w, 1);
    }

    int fin = 1;
    for (int i = 0; i < brick_count; i++) {
      if (bricks[i].active == 1) {
        fin = 0;
      }
    }
    if (fin == 1) {
      SDL_Delay(2000);
      running = SDL_FALSE;
      printf("C'est gagné ! GG !\n");
    }

    move_ball(&ball, screen_w, screen_h);
    gerer_collisions_bricks(&ball, bricks, brick_count);
    check_collision_player(&ball, &j);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    draw_player(renderer, &j);
    draw_bricks(renderer, bricks, brick_count);
    draw_balle(renderer, &ball);

    SDL_RenderPresent(renderer);
    SDL_Delay(16);
  }

  /* on referme proprement la SDL */
  end_sdl(1, "Normal ending", window, renderer);
  return EXIT_SUCCESS;
}