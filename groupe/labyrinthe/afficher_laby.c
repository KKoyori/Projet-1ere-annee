#include "afficher_laby.h"
#include <stdio.h>
#include <stdlib.h>

void afficher_labyrinthe(SDL_Renderer *renderer, SDL_Texture *tileset,
                         int matrice[WIDTH][HEIGHT]) {
  SDL_Rect dest = {0, 0, TILE_SIZE, TILE_SIZE};
  SDL_Rect src = {0, 0, 32, 32};
  float scale = 800.0f / (WIDTH * TILE_SIZE);
  SDL_RenderSetScale(
      renderer, scale,
      scale); // Pour que l'échelle du laby se fasse en fct de sa taille (WIDTH)

  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      int val = matrice[y][x]; // Valeur dans la matrice (entre 0 et 15)
      int col;
      int row;

      int compteurCoins = 0; // Compteur pour savoir quel coin afficher
      // 0 - Pas de coin (même système que pour les murs mais pour les coins)
      // 1 - Coin haut gauche
      // 2 - Coin haut droit
      // 4 - Coin bas droit
      // 8 - Coin bas gauche
      // Les sommes sont plusieurs coins en même temps

      int valVoisinHaut = (y > 0) ? matrice[y - 1][x] : 0;
      int valVoisinDroite = (x < WIDTH - 1) ? matrice[y][x + 1] : 0;
      int valVoisinBas = (y < HEIGHT - 1) ? matrice[y + 1][x] : 0;
      int valVoisinGauche = (x > 0) ? matrice[y][x - 1] : 0;

      switch (val) {
      case 0: // Pas de mur
        // Coin haut gauche
        if (valVoisinHaut == 8 || valVoisinHaut == 9 || valVoisinHaut == 10 ||
            valVoisinHaut == 11 || valVoisinGauche == 1 ||
            valVoisinGauche == 9 || valVoisinGauche == 5 ||
            valVoisinGauche == 13) {
          compteurCoins += 1;
        }

        // Coin haut droit
        if (valVoisinHaut == 2 || valVoisinHaut == 3 || valVoisinHaut == 10 ||
            valVoisinHaut == 11 || valVoisinDroite == 1 ||
            valVoisinDroite == 3 || valVoisinDroite == 5 ||
            valVoisinDroite == 7) {
          compteurCoins += 2;
        }

        // Coin bas droit
        if (valVoisinDroite == 4 || valVoisinDroite == 6 ||
            valVoisinDroite == 5 || valVoisinDroite == 7 || valVoisinBas == 2 ||
            valVoisinBas == 6 || valVoisinBas == 10 || valVoisinBas == 14) {
          compteurCoins += 4;
        }

        // Coin bas gauche
        if (valVoisinBas == 8 || valVoisinBas == 12 || valVoisinBas == 10 ||
            valVoisinBas == 14 || valVoisinGauche == 4 ||
            valVoisinGauche == 12 || valVoisinGauche == 5 ||
            valVoisinGauche == 13) {
          compteurCoins += 8;
        }

        // Maintenant on prend le bon sprite
        switch (compteurCoins) {
        case 0: // Pas de coin
          col = 2;
          row = 3;
          break;
        case 1: // Coin haut gauche, droit, bas droit et bas
                // gauche
          col = 5;
          row = 1;
          break;
        case 2: // Coin haut droit
          col = 4;
          row = 1;
          break;
        case 3: // Coin haut gauche et droit
          col = 7;
          row = 2;
          break;
        case 4: // Coin bas droit
          col = 4;
          row = 0;
          break;
        case 5: // Coin haut gauche et bas droit
          col = 4;
          row = 4;
          break;
        case 6: // Coin haut droit et bas droit
          col = 4;
          row = 3;
          break;
        case 7: // Coin haut gauche, droit et bas droit
          col = 5;
          row = 5;
          break;
        case 8: // Coin bas gauche
          col = 5;
          row = 0;
          break;
        case 9: // Coin haut gauche et bas gauche
          col = 5;
          row = 3;
          break;
        case 10: // Coin haut droit et bas gauche
          col = 3;
          row = 4;
          break;
        case 11: // Coin haut gauche, droit et bas gauche
          col = 6;
          row = 5;
          break;
        case 12: // Coin bas droit et bas gauche
          col = 6;
          row = 2;
          break;
        case 13: // Coin haut gauche, bas droit et bas gauche
          col = 4;
          row = 5;
          break;
        case 14: // Coin haut droit, bas droit et bas gauche
          col = 3;
          row = 5;
          break;
        case 15: // Tous les coins
          col = 3;
          row = 3;
          break;
        }
        break;

      case 1: // Mur en haut
        // 2 cas à tester : coins bas gauche et bas droit
        // Coin bas droit
        if (valVoisinDroite == 4 || valVoisinDroite == 6 ||
            valVoisinDroite == 5 || valVoisinDroite == 7 || valVoisinBas == 2 ||
            valVoisinBas == 6 || valVoisinBas == 10 || valVoisinBas == 14) {
          compteurCoins += 4;
        }

        // Coin bas gauche
        if (valVoisinBas == 8 || valVoisinBas == 12 || valVoisinBas == 10 ||
            valVoisinBas == 14 || valVoisinGauche == 4 ||
            valVoisinGauche == 12 || valVoisinGauche == 5 ||
            valVoisinGauche == 13) {
          compteurCoins += 8;
        }

        switch (compteurCoins) {
        case 0: // Pas de coin
          col = 2;
          row = 5;
          break;
        case 4: // Coin bas droit
          col = 6;
          row = 4;
          break;
        case 8: // Coin bas gauche
          col = 5;
          row = 4;
          break;
        case 12: // Coin bas droit et bas gauche
          col = 7;
          row = 1;
          break;
        }
        break;

      case 2: // Mur à droite
        // 2 cas à tester : coins haut gauche et bas gauche
        // Coin haut gauche
        if (valVoisinHaut == 8 || valVoisinHaut == 9 || valVoisinHaut == 10 ||
            valVoisinHaut == 11 || valVoisinGauche == 1 ||
            valVoisinGauche == 9 || valVoisinGauche == 5 ||
            valVoisinGauche == 13) {
          compteurCoins += 1;
        }

        // Coin bas gauche
        if (valVoisinBas == 8 || valVoisinBas == 12 || valVoisinBas == 10 ||
            valVoisinBas == 14 || valVoisinGauche == 4 ||
            valVoisinGauche == 12 || valVoisinGauche == 5 ||
            valVoisinGauche == 13) {
          compteurCoins += 8;
        }

        switch (compteurCoins) {
        case 0:
          col = 1;
          row = 3;
          break;
        case 1: // Coin haut gauche
          col = 0;
          row = 4;
          break;
        case 8: // Coin bas gauche
          col = 2;
          row = 4;
          break;
        case 9: // Coin haut gauche et bas gauche
          col = 6;
          row = 1;
          break;
        }
        break;

      case 3: // Mur en haut et à droite
        // 1 cas à tester : coin bas gauche

        // Coin bas gauche
        if (valVoisinBas == 8 || valVoisinBas == 12 || valVoisinBas == 10 ||
            valVoisinBas == 14 || valVoisinGauche == 4 ||
            valVoisinGauche == 12 || valVoisinGauche == 5 ||
            valVoisinGauche == 13) {
          compteurCoins += 8;
        }

        switch (compteurCoins) {
        case 0: // Pas de coin
          col = 3;
          row = 0;
          break;
        case 8: // Coin bas gauche
          col = 1;
          row = 0;
          break;
        }
        break;

      case 4: // Mur en bas
        // 2 cas à tester : coins haut gauche et haut droit
        // Coin haut gauche
        if (valVoisinHaut == 8 || valVoisinHaut == 9 || valVoisinHaut == 10 ||
            valVoisinHaut == 11 || valVoisinGauche == 1 ||
            valVoisinGauche == 9 || valVoisinGauche == 5 ||
            valVoisinGauche == 13) {
          compteurCoins += 1;
        }
        // Coin haut droit
        if (valVoisinHaut == 2 || valVoisinHaut == 3 || valVoisinHaut == 10 ||
            valVoisinHaut == 11 || valVoisinDroite == 1 ||
            valVoisinDroite == 3 || valVoisinDroite == 5 ||
            valVoisinDroite == 7) {
          compteurCoins += 2;
        }

        switch (compteurCoins) {
        case 0: // Pas de coin
          col = 1;
          row = 5;
          break;
        case 1: // Coin haut gauche
          col = 0;
          row = 5;
          break;
        case 2: // Coin haut droit
          col = 7;
          row = 4;
          break;
        case 3: // Coin haut gauche et droit
          col = 6;
          row = 0;
          break;
        }
        break;

      case 5: // Mur en haut et en bas
        // pas de cas à tester
        col = 7;
        row = 0;
        break;

      case 6: // Mur en bas et à droite
        // 1 cas à tester : coin haut gauche
        // Coin haut gauche
        if (valVoisinHaut == 8 || valVoisinHaut == 9 || valVoisinHaut == 10 ||
            valVoisinHaut == 11 || valVoisinGauche == 1 ||
            valVoisinGauche == 9 || valVoisinGauche == 5 ||
            valVoisinGauche == 13) {
          compteurCoins += 1;
        }

        switch (compteurCoins) {
        case 0:
          col = 3;
          row = 1;
          break;
        case 1: // Coin haut gauche
          col = 1;
          row = 1;
          break;
        }
        break;

      case 7: // Mur en haut, en bas et à droite
        // pas de cas à tester
        col = 2;
        row = 2;
        break;

      case 8: // Mur à gauche
        // 2 cas à tester : coins haut droit et bas droit
        // Coin haut droit
        if (valVoisinHaut == 2 || valVoisinHaut == 3 || valVoisinHaut == 10 ||
            valVoisinHaut == 11 || valVoisinDroite == 1 ||
            valVoisinDroite == 3 || valVoisinDroite == 5 ||
            valVoisinDroite == 7) {
          compteurCoins += 2;
        }

        // Coin bas droit
        if (valVoisinDroite == 4 || valVoisinDroite == 6 ||
            valVoisinDroite == 5 || valVoisinDroite == 7 || valVoisinBas == 2 ||
            valVoisinBas == 6 || valVoisinBas == 10 || valVoisinBas == 14) {
          compteurCoins += 4;
        }

        switch (compteurCoins) {
        case 0: // Pas de coin
          col = 0;
          row = 3;
          break;
        case 2: // Coin haut droit
          col = 7;
          row = 3;
          break;
        case 4: // Coin bas droit
          col = 1;
          row = 4;
          break;
        case 6: // Coin haut droit et bas droit
          col = 1;
          row = 2;
          break;
        }
        break;

      case 9: // Mur en haut et à gauche
        // 1 cas à tester : coin bas droit
        // Coin bas droit
        if (valVoisinDroite == 4 || valVoisinDroite == 6 ||
            valVoisinDroite == 5 || valVoisinDroite == 7 || valVoisinBas == 2 ||
            valVoisinBas == 6 || valVoisinBas == 10 || valVoisinBas == 14) {
          compteurCoins += 4;
        }

        switch (compteurCoins) {
        case 0: // Pas de coin
          col = 2;
          row = 0;
          break;
        case 4: // Coin bas droit
          col = 0;
          row = 0;
          break;
        }
        break;

      case 10: // Mur à gauche et à droite
        // pas de cas à tester
        col = 0;
        row = 2;
        break;

      case 11: // Mur en haut, à gauche et à droite
        // pas de cas à tester
        col = 5;
        row = 2;
        break;

      case 12: // Mur en bas et à gauche
        // 1 cas à tester : coin haut droit
        // Coin haut droit
        if (valVoisinHaut == 2 || valVoisinHaut == 3 || valVoisinHaut == 10 ||
            valVoisinHaut == 11 || valVoisinDroite == 1 ||
            valVoisinDroite == 3 || valVoisinDroite == 5 ||
            valVoisinDroite == 7) {
          compteurCoins += 2;
        }

        switch (compteurCoins) {
        case 0: // Pas de coin
          col = 2;
          row = 1;
          break;
        case 2: // Coin haut droit
          col = 0;
          row = 1;
          break;
        }
        break;

      case 13: // Mur en haut, en bas et à gauche
        // pas de cas à tester
        col = 3;
        row = 2;
        break;

      case 14: // Mur en bas, à gauche et à droite
        // pas de cas à tester
        col = 4;
        row = 2;
        break;

      case 15: // Mur partout
        // pas de cas à tester
        col = 6;
        row = 3;
        break;
      default:
        col = 7;
        row = 5;
        break;
      }

      src.x = col * 32;
      src.y = row * 32;

      dest.x = x * TILE_SIZE;
      dest.y = y * TILE_SIZE;

      SDL_RenderCopy(renderer, tileset, &src, &dest);
    }
  }
}
