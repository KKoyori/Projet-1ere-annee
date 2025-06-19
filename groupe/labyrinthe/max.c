#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20  // Largeur du labyrinthe
#define HEIGHT 10 // Hauteur du labyrinthe

typedef struct {
  int x1, y1, x2, y2; // Coordonnées des cellules connectées par l'arête
  int weight;         // Poids de l'arête
} Edge;

typedef struct {
  int parent;
  int rank;
} Subset;

void initializeSubset(Subset subsets[], int size) {
  for (int i = 0; i < size; i++) {
    subsets[i].parent = i;
    subsets[i].rank = 0;
  }
}

int find(Subset subsets[], int i) {
  if (subsets[i].parent != i) {
    subsets[i].parent = find(subsets, subsets[i].parent);
  }
  return subsets[i].parent;
}

void unionSubsets(Subset subsets[], int x, int y) {
  int rootX = find(subsets, x);
  int rootY = find(subsets, y);

  if (rootX == rootY)
    return;

  if (subsets[rootX].rank < subsets[rootY].rank) {
    subsets[rootX].parent = rootY;
  } else if (subsets[rootX].rank > subsets[rootY].rank) {
    subsets[rootY].parent = rootX;
  } else {
    subsets[rootY].parent = rootX;
    subsets[rootX].rank++;
  }
}

int compareEdges(const void *a, const void *b) {
  return ((Edge *)a)->weight - ((Edge *)b)->weight;
}

void generateMaze(char maze[2 * HEIGHT + 1][2 * WIDTH + 1]) {
  Edge edges[HEIGHT * WIDTH * 2];
  int edgeCount = 0;

  // Initialisation des arêtes entre cellules adjacentes
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x < WIDTH - 1) { // Arête horizontale
        edges[edgeCount++] = (Edge){x, y, x + 1, y, rand()};
      }
      if (y < HEIGHT - 1) { // Arête verticale
        edges[edgeCount++] = (Edge){x, y, x, y + 1, rand()};
      }
    }
  }

  // Trier les arêtes par poids pour Kruskal
  qsort(edges, edgeCount, sizeof(Edge), compareEdges);

  // Initialiser Union-Find
  Subset subsets[WIDTH * HEIGHT];
  initializeSubset(subsets, WIDTH * HEIGHT);

  // Initialiser le labyrinthe avec des murs partout
  for (int y = 0; y < 2 * HEIGHT + 1; y++) {
    for (int x = 0; x < 2 * WIDTH + 1; x++) {
      maze[y][x] = (y % 2 == 0 || x % 2 == 0) ? '#' : ' ';
    }
  }

  int main() {
    srand(time(NULL)); // Initialiser le générateur aléatoire

    char maze[2 * HEIGHT + 1][2 * WIDTH + 1];

    generateMaze(maze);

    printf("Labyrinthe généré avec Kruskal (sans cycles) :\n");
    printMaze(maze);

    return 0;
  }
