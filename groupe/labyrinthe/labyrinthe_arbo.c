#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include "graphe.h"

#define MAX_ROWS 300
#define MAX_COLS 300
#define DIRS 4

typedef struct {
    int x1, y1, x2, y2;
} arete;

int rows, cols;
int total_cells;

bool walls[MAX_ROWS][MAX_COLS][DIRS];

int dirX[DIRS] = {0, 1, 0, -1};
int dirY[DIRS] = {-1, 0, 1, 0};

// identifiant :permet de représenter le tableau 2D en tab 1D
int identifiant_case(int x, int y) {
    return y * cols + x;
}

// supprime des murs entre deux cell
void remove_wall(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    if (dx == 1) {
        walls[y1][x1][1] = false;
        walls[y2][x2][3] = false;
    } else if (dx == -1) {
        walls[y1][x1][3] = false;
        walls[y2][x2][1] = false;
    } else if (dy == 1) {
        walls[y1][x1][2] = false;
        walls[y2][x2][0] = false;
    } else if (dy == -1) {
        walls[y1][x1][0] = false;
        walls[y2][x2][2] = false;
    }
}

// Mélange aléatoire des arêtes algo de fisher_yate donné
void fisher_yate(arete *tab_arretes, int count) {
    for (int i = count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        arete tmp = tab_arretes[i];
        tab_arretes[i] = tab_arretes[j];
        tab_arretes[j] = tmp;
    }
}

void generate_kruskal() {
    int *tab = malloc(rows * cols * sizeof(int));
    int *hauteur = malloc(rows * cols * sizeof(int));

    creerPartition(tab, hauteur, rows * cols);

    // Initialisation : tous les murs présents
    for (int y = 0; y < rows; y++)
        for (int x = 0; x < cols; x++)
            for (int d = 0; d < DIRS; d++)
                walls[y][x][d] = true;

    // Génération des arêtes possibles
    arete *tab_aretes = malloc(rows * cols * 2 * sizeof(arete));
    int compeur_aretes = 0;
    for (int y = 0; y < rows; y++) {
        for (int x = 0; x < cols; x++) {
            if (x < cols - 1)
                tab_aretes[compeur_aretes++] = (arete){x, y, x + 1, y};
            if (y < rows - 1)
                tab_aretes[compeur_aretes++] = (arete){x, y, x, y + 1};
        }
    }

    // Mélange des arêtes (fisher_yate)
    fisher_yate(tab_aretes, compeur_aretes);

    // Kruskal
    for (int i = 0; i < compeur_aretes; i++) {
        arete e = tab_aretes[i];
        int id1 = identifiant_case(e.x1, e.y1);
        int id2 = identifiant_case(e.x2, e.y2);

        if (trouverRacine(tab, id1) != trouverRacine(tab, id2)) { //si elles sont pas de la même classe
            fusionner(tab, hauteur, id1, id2); //représente casser le mur

            remove_wall(e.x1, e.y1, e.x2, e.y2);
        }
    }

    walls[rows - 1][cols - 1][1] = false; // sortie

    free(tab_aretes);
    free(tab);
    free(hauteur);
}

void generate_kruskal_non_arborescent(float p) {
    int *tab = malloc(rows * cols * sizeof(int));
    int *hauteur = malloc(rows * cols * sizeof(int));

    creerPartition(tab, hauteur, rows * cols);

    // Tous les murs présents
    for (int y = 0; y < rows; y++)
        for (int x = 0; x < cols; x++)
            for (int d = 0; d < DIRS; d++)
                walls[y][x][d] = true;

    // Génération des arêtes possibles
    arete *tab_aretes = malloc(rows * cols * 2 * sizeof(arete));
    int compeur_aretes = 0;
    for (int y = 0; y < rows; y++) {
        for (int x = 0; x < cols; x++) {
            if (x < cols - 1)
                tab_aretes[compeur_aretes++] = (arete){x, y, x + 1, y};
            if (y < rows - 1)
                tab_aretes[compeur_aretes++] = (arete){x, y, x, y + 1};
        }
    }

    fisher_yate(tab_aretes, compeur_aretes);

    for (int i = 0; i < compeur_aretes; i++) {
        arete e = tab_aretes[i];
        int id1 = identifiant_case(e.x1, e.y1);
        int id2 = identifiant_case(e.x2, e.y2);

        bool racines_diff = trouverRacine(tab, id1) != trouverRacine(tab, id2);
        bool casser_mur_par_hasard = ((float)rand() / RAND_MAX) < p;

        if (racines_diff || casser_mur_par_hasard) {
            if (racines_diff)
                fusionner(tab, hauteur, id1, id2); // fusion seulement si racines différentes

            remove_wall(e.x1, e.y1, e.x2, e.y2);
        }
    }

    walls[rows - 1][cols - 1][1] = false; // sortie

    free(tab_aretes);
    free(tab);
    free(hauteur);
}


// Affichage du labyrinthe dans la console
void print_maze() {
    for (int y = 0; y < rows; y++) {
        for (int x = 0; x < cols; x++) {
            printf("+");
            printf(walls[y][x][0] ? "---" : "   ");
        }
        printf("+\n");

        for (int x = 0; x < cols; x++) {
            printf(walls[y][x][3] ? "|" : " ");
            printf("   ");
        }
        printf(walls[y][cols - 1][1] ? "|\n" : " \n"); // sortie
    }

    for (int x = 0; x < cols; x++) {
        printf("+---");
    }
    printf("+\n");
}

int main() {
    srand(time(NULL));
    rows = 10;
    cols = 10;
    total_cells = rows * cols;

    generate_kruskal_non_arborescent(0.7);
    print_maze();

    return 0;
}
