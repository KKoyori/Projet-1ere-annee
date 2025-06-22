#ifndef TAS_STAR
#define TAS_STAR


typedef int (*heuristique_t)(int x1, int y1, int x2, int y2);

// Structure pour stocker une entrée dans le tas avec priorité
typedef struct {
    int node;     // numéro du nœud (case)
    int priority; // f[node] = dist[node] + heuristique
} ElementTas;

#define TAS_TAILLE_MAX 100

typedef struct {
    ElementTas tab[TAS_TAILLE_MAX];
    int taille;
    int position[TAS_TAILLE_MAX];  // position[node] = index dans tab ou -1 si absent
} TasMinAstar;


int parent_tas(int i);
int gauche_tas(int i);
int droite_tas(int i);

void inserer_tas(TasMinAstar *tas, int node, int priority);
void descendre_tas(TasMinAstar *tas, int i);
void monter_tas(TasMinAstar *tas, int i);
void echanger_element(TasMinAstar *tas, int i, int j);
ElementTas extraire_min_tas(TasMinAstar *tas);
void init_tas(TasMinAstar *tas);

#endif