#include <stdio.h>
#include <stdlib.h>

// Structure pour représenter une arête
struct Edge {
    int src, dest, weight;
};

// Structure pour représenter un graphe
struct Graph {
    int V, E; // Nombre de sommets et d'arêtes
    struct Edge* edges;
};

// Structure pour représenter un sous-ensemble pour l'Union-Find
struct Subset {
    int parent;
    int rank;
};

// Fonction pour créer un graphe avec V sommets et E arêtes
struct Graph* createGraph(int V, int E) {
    struct Graph* graph = (struct Graph*)malloc(sizeof(struct Graph));
    graph->V = V;
    graph->E = E;
    graph->edges = (struct Edge*)malloc(E * sizeof(struct Edge));
    return graph;
}

// Trouver la racine d'un ensemble avec compression de chemin
int find(struct Subset subsets[], int i) {
    if (subsets[i].parent != i) {
        subsets[i].parent = find(subsets, subsets[i].parent);
    }
    return subsets[i].parent;
}

// Union de deux ensembles
void Union(struct Subset subsets[], int x, int y) {
    int rootX = find(subsets, x);
    int rootY = find(subsets, y);

    if (subsets[rootX].rank < subsets[rootY].rank) {
        subsets[rootX].parent = rootY;
    } else if (subsets[rootX].rank > subsets[rootY].rank) {
        subsets[rootY].parent = rootX;
    } else {
        subsets[rootY].parent = rootX;
        subsets[rootX].rank++;
    }
}

// Comparateur pour trier les arêtes par poids croissant
int compareEdges(const void* a, const void* b) {
    struct Edge* edgeA = (struct Edge*)a;
    struct Edge* edgeB = (struct Edge*)b;
    return edgeA->weight - edgeB->weight;
}

// Algorithme de Kruskal
void kruskalMST(struct Graph* graph) {
    int V = graph->V;
    struct Edge result[V]; // Stocker les arêtes du MST
    int e = 0; // Compteur pour les arêtes du MST
    int i = 0; // Compteur pour les arêtes triées

    // Trier les arêtes par poids croissant
    qsort(graph->edges, graph->E, sizeof(graph->edges[0]), compareEdges);

    // Allouer de la mémoire pour les sous-ensembles
    struct Subset* subsets = (struct Subset*)malloc(V * sizeof(struct Subset));

    for (int v = 0; v < V; ++v) {
        subsets[v].parent = v;
        subsets[v].rank = 0;
    }

    while (e < V - 1 && i < graph->E) {
        struct Edge nextEdge = graph->edges[i++];

        int x = find(subsets, nextEdge.src);
        int y = find(subsets, nextEdge.dest);

        if (x != y) {
            result[e++] = nextEdge;
            Union(subsets, x, y);
        }
    }

    printf("Les arêtes de l'arbre couvrant de poids minimal sont:\n");
    for (i = 0; i < e; ++i) {
        printf("(%d, %d) -> poids %d\n", result[i].src, result[i].dest, result[i].weight);
    }

    free(subsets);
}

int main() {
    int V = 4; // Nombre de sommets
    int E = 5; // Nombre d'arêtes
    struct Graph* graph = createGraph(V, E);

    // Ajouter des arêtes
    graph->edges[0].src = 0;
    graph->edges[0].dest = 1;
    graph->edges[0].weight = 10;

    graph->edges[1].src = 0;
    graph->edges[1].dest = 2;
    graph->edges[1].weight = 6;

    graph->edges[2].src = 0;
    graph->edges[2].dest = 3;
    graph->edges[2].weight = 5;

    graph->edges[3].src = 1;
    graph->edges[3].dest = 3;
    graph->edges[3].weight = 15;

    graph->edges[4].src = 2;
    graph->edges[4].dest = 3;
    graph->edges[4].weight = 4;

    kruskalMST(graph);

    free(graph->edges);
    free(graph);

    return 0;
}
