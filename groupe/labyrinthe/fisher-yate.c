#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10  // Largeur du labyrinthe
#define HEIGHT 10 // Hauteur du labyrinthe

typedef struct {
  int x1, y1, x2, y2; // Coordonnées des cellules connectées par l'arête
  int weight;         // Poids de l'arête (plus utile ici, mais on garde)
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
    return find(subsets, subsets[i].parent);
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

// Mélange aléatoire des arêtes avec Fisher-Yates
void shuffleEdges(Edge edges[], int n) {
  for (int i = n - 1; i > 0; i--) {
    int j = rand() % (i + 1);
    Edge temp = edges[i];
    edges[i] = edges[j];
    edges[j] = temp;
  }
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

  // Mélanger aléatoirement les arêtes au lieu de trier
  shuffleEdges(edges, edgeCount);

  // Initialiser Union-Find
  Subset subsets[WIDTH * HEIGHT];
  initializeSubset(subsets, WIDTH * HEIGHT);

  // Initialiser le labyrinthe avec des murs partout
  for (int y = 0; y < 2 * HEIGHT + 1; y++) {
    for (int x = 0; x < 2 * WIDTH + 1; x++) {
      maze[y][x] = (y % 2 == 0 || x % 2 == 0) ? '#' : ' ';
    }
  }

  // Construire l'arbre couvrant (labyrinthe sans cycles)
  for (int i = 0; i < edgeCount; i++) {
    Edge e = edges[i];
    int cell1 = e.y1 * WIDTH + e.x1;
    int cell2 = e.y2 * WIDTH + e.x2;

    if (find(subsets, cell1) != find(subsets, cell2)) {
      unionSubsets(subsets, cell1, cell2);

      // Supprimer le mur entre les deux cellules
      if (e.x1 != e.x2) { // Mur horizontal à enlever
        maze[2 * e.y1 + 1][2 * e.x1 + 2] = ' ';
      } else { // Mur vertical à enlever
        maze[2 * e.y1 + 2][2 * e.x1 + 1] = ' ';
      }
    }
  }
}

// Affichage amélioré du labyrinthe
void printMaze(char maze[2 * HEIGHT + 1][2 * WIDTH + 1]) {
  for (int y = 0; y < 2 * HEIGHT + 1; y++) {
    for (int x = 0; x < 2 * WIDTH + 1; x++) {
      if (maze[y][x] == '#') {
        printf("█"); // Mur
      } else {
        printf(" "); // Passage
      }
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL)); // Initialiser le générateur aléatoire

  char maze[2 * HEIGHT + 1][2 * WIDTH + 1];

  generateMaze(maze);

  printf("Labyrinthe généré avec Kruskal + ordre aléatoire (Fisher-Yates) :\n");
  printMaze(maze);

  return 0;
}
