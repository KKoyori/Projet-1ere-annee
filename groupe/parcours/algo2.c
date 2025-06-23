#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Structure pour un point dans le labyrinthe
typedef struct Point {
    int x, y;
} Point;

// Structure pour un nœud dans la liste des points à explorer
typedef struct Node {
    Point point;
    struct Node *next;
} Node;

// Fonction pour créer un nouveau nœud
Node* createNode(int x, int y) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->point.x = x;
    newNode->point.y = y;
    newNode->next = NULL;
    return newNode;
}

// Fonction pour ajouter un nœud à la liste
void addNode(Node **head, int x, int y) {
    Node* newNode = createNode(x, y);
    newNode->next = *head;
    *head = newNode;
}

// Fonction pour vérifier si un point a déjà été visité
bool isVisited(bool **visited, int x, int y) {
    return visited[x][y];
}

// Fonction pour marquer un point comme visité
void markVisited(bool **visited, int x, int y) {
    visited[x][y] = true;
}

// Fonction principale de l'algorithme flood fill
void floodFill(int *maze, int width, int height, int startX, int startY, int destX, int destY) {
    bool **visited = (bool **)malloc(height * sizeof(bool *));
    for (int i = 0; i < height; i++) {
        visited[i] = (bool *)malloc(width * sizeof(bool));
        for (int j = 0; j < width; j++) {
            visited[i][j] = false;
        }
    }

    Node *open = NULL;
    addNode(&open, startX, startY);
    markVisited(visited, startX, startY);

    int directions[4][2] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}}; // Haut, Droite, Bas, Gauche

    while (open != NULL) {
        Node *currentNode = open;
        open = open->next;
        Point currentPoint = currentNode->point;
        free(currentNode);

        if (currentPoint.x == destX && currentPoint.y == destY) {
            printf("Destination reached: (%d, %d)\n", destX, destY);
            break;
        }

        for (int i = 0; i < 4; i++) {
            int nx = currentPoint.x + directions[i][0];
            int ny = currentPoint.y + directions[i][1];

            if (nx >= 0 && nx < height && ny >= 0 && ny < width && !isVisited(visited, nx, ny)) {
                int walls = maze[currentPoint.x * width + currentPoint.y];
                int neighborWalls = maze[nx * width + ny];
                bool canPass = false;

                switch (i) {
                    case 0: // Haut
                        canPass = !(walls & 1) && !(neighborWalls & 4);
                        break;
                    case 1: // Droite
                        canPass = !(walls & 2) && !(neighborWalls & 8);
                        break;
                    case 2: // Bas
                        canPass = !(walls & 4) && !(neighborWalls & 1);
                        break;
                    case 3: // Gauche
                        canPass = !(walls & 8) && !(neighborWalls & 2);
                        break;
                }

                if (canPass) {
                    addNode(&open, nx, ny);
                    markVisited(visited, nx, ny);
                    printf("Moving to: (%d, %d)\n", nx, ny);
                }
            }
        }
    }

    if (open == NULL) {
        printf("Destination not reachable.\n");
    }

    // Libérer la mémoire
    for (int i = 0; i < height; i++) {
        free(visited[i]);
    }
    free(visited);
}

int main() {
    int width = 5, height = 5;
    int maze[] = {
        9, 7, 11, 13, 1, 
        10, 11, 8, 7, 10, 
        12, 0, 4, 7, 10,
        11, 8, 5, 5, 6, 
        4, 4, 5, 5, 7  
    };

    int startX = 0, startY = 0; // Coordonnées de départ
    int destX = 4, destY = 4; // Coordonnées de destination

    floodFill(maze, width, height, startX, startY, destX, destY);

    return 0;
}
