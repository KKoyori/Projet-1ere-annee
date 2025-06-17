#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_HEIGHT 20
#define SCREEN_WIDTH 50
#define WORLD_WIDTH 100

// Fonction pour initialiser le monde avec des immeubles en ASCII
void init_ascii_buildings(char world[SCREEN_HEIGHT][WORLD_WIDTH]) {
  // Remplir le tableau avec des espaces vides
  for (int i = 0; i < SCREEN_HEIGHT; i++) {
    for (int j = 0; j < WORLD_WIDTH; j++) {
      world[i][j] = ' ';
    }
  }

  // Ajouter des étoiles dans le ciel
  int num_stars = 15; // Nombre d'étoiles aléatoires
  for (int s = 0; s < num_stars; s++) {
    int x = rand() % WORLD_WIDTH;
    int y = rand() %
            (SCREEN_HEIGHT / 3); // Placer les étoiles dans le tiers supérieur
    world[y][x] = '*';
  }

  // Générer les immeubles
  for (int i = 0; i < WORLD_WIDTH;
       i += 10) {                 // Créer un immeuble tous les 10 caractères
    int height = 5 + rand() % 10; // Hauteur aléatoire entre 5 et 15
    int width = 4 + rand() % 3;   // Largeur aléatoire entre 4 et 6

    // Générer le toit
    for (int w = 0; w < width && i + w < WORLD_WIDTH; w++) {
      world[SCREEN_HEIGHT - height][i + w] = '=';
    }

    // Générer les murs
    for (int h = 1; h < height; h++) {
      for (int w = 0; w < width && i + w < WORLD_WIDTH; w++) {
        world[SCREEN_HEIGHT - height + h][i + w] = '|';
      }
    }
  }
}

// Fonction pour afficher le monde dans une fenêtre défilante
void render_ascii_world(char world[SCREEN_HEIGHT][WORLD_WIDTH],
                        int viewport_start, bool attacking) {
  for (int i = 0; i < SCREEN_HEIGHT - 1; i++) { // Afficher le paysage
    for (int j = 0; j < SCREEN_WIDTH; j++) {
      putchar(world[i][(viewport_start + j) % WORLD_WIDTH]);
    }
    putchar('\n');
  }

  // Afficher le joueur au bas de l'écran
  for (int j = 0; j < SCREEN_WIDTH; j++) {
    if (j == SCREEN_WIDTH / 2) {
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
  srand(time(NULL)); // Initialiser le générateur aléatoire

  char world[SCREEN_HEIGHT][WORLD_WIDTH];
  init_ascii_buildings(world);

  int viewport_start = 0; // Position initiale de la fenêtre sur le monde
  bool running = true;
  bool attacking = false;

  printf("Bienvenue dans le jeu ASCII avec des immeubles et des étoiles !\n");
  printf("Commandes : 'q' pour gauche, 'd' pour droite, 'f' pour attaquer, 'e' "
         "pour quitter.\n\n");

  while (running) {
    system("clear"); // Efface l'écran (sous UNIX ; utilisez `cls` sous Windows)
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
