#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_SIZE 100

// Directions: haut, droite, bas, gauche
const int dx[] = {1, 0, -1, 0}; // Inversé pour correspondre à x comme lignes
const int dy[] = {0, 1, 0, -1};
const int directionValues[] = {4, 2, 1, 8}; // Ajusté pour correspondre aux nouvelles directions

typedef struct {
    int x, y;
} Point;

int maze[MAX_SIZE][MAX_SIZE];
int distance[MAX_SIZE][MAX_SIZE];
bool visited[MAX_SIZE][MAX_SIZE];
int width, height;

bool isValid(int x, int y) {
    return x >= 0 && x < height && y >= 0 && y < width; // Inversé x et y
}

int getMazeValue(int x, int y) {
    return maze[x][y]; // Inversé x et y
}

void initializeDistances(Point destination) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            distance[i][j] = INT_MAX;
            visited[i][j] = false;
        }
    }
    distance[destination.x][destination.y] = 0; // Inversé x et y
}

void calculateInitialDistances() {
    bool updated;
    do {
        updated = false;
        for (int x = 0; x < height; x++) {
            for (int y = 0; y < width; y++) {
                if (distance[x][y] != INT_MAX) {
                    for (int d = 0; d < 4; d++) {
                        int nx = x + dx[d];
                        int ny = y + dy[d];
                        if (isValid(nx, ny) && !(getMazeValue(x, y) & directionValues[d])) {
                            int newDistance = distance[x][y] + 1;
                            if (newDistance < distance[nx][ny]) {
                                distance[nx][ny] = newDistance;
                                updated = true;
                            }
                        }
                    }
                }
            }
        }
    } while (updated);
}

Point findNextNode(Point currentNode) {
    Point nextNode = {-1, -1};
    int minDistance = INT_MAX;
    for (int d = 0; d < 4; d++) {
        int nx = currentNode.x + dx[d];
        int ny = currentNode.y + dy[d];
        if (isValid(nx, ny) && !(getMazeValue(currentNode.x, currentNode.y) & directionValues[d])) {
            if (distance[nx][ny] < minDistance) {
                minDistance = distance[nx][ny];
                nextNode.x = nx;
                nextNode.y = ny;
            }
        }
    }
    return nextNode;
}

void pathfindingAlgorithm(Point start, Point destination) {
    initializeDistances(destination);
    calculateInitialDistances();

    for(int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%d ", distance[i][j]);
        }
        printf("\n");
    }

    Point currentNode = start;
    printf("Start at position: (%d, %d)\n", currentNode.x, currentNode.y);

    while (currentNode.x != destination.x || currentNode.y != destination.y) {
        Point nextNode = findNextNode(currentNode);
        if (nextNode.x == -1 && nextNode.y == -1) {
            printf("No path found to destination.\n");
            return;
        }
        currentNode = nextNode;
        printf("Moved to position: (%d, %d)\n", currentNode.x, currentNode.y);
    }
    printf("Destination reached at position: (%d, %d)!\n", currentNode.x, currentNode.y);
}

int main() {
    int exampleMaze[][5] = {
        {9, 7, 11, 13, 1}, 
        {10, 11, 8, 7, 10}, 
        {12, 0, 4, 7, 10},
        {11, 8, 5, 5, 6}, 
        {4, 4, 5, 5, 7}
    };

    width = 5;
    height = 5;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            maze[i][j] = exampleMaze[i][j];
        }
    }

    Point start = {0, 0};
    Point destination = {0, 4};

    pathfindingAlgorithm(start, destination);

    return 0;
}
