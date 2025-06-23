
#include "fisher-yate.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "tas_star.h"
#include "a_star.h"
#include <math.h>
#include <limits.h>

#define WIDTH 10
#define HEIGHT 10

#define TAILLE_MAX 10
#define NB_MAX_ARETES (TAILLE_MAX * (TAILLE_MAX - 1) / 2)

int manhattan(int x1, int y1, int x2, int y2)
{
    return abs(x1 - x2) + abs(y1 - y2);
}

int euclidienne(int x1, int y1, int x2, int y2)
{
    return (int)(sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)));
}

int tchebychev(int x1, int y1, int x2, int y2)
{
    return (x1 > x2 ? x1 - x2 : x2 - x1) > (y1 > y2 ? y1 - y2 : y2 - y1)
               ? (x1 > x2 ? x1 - x2 : x2 - x1)
               : (y1 > y2 ? y1 - y2 : y2 - y1);
}

int coord_to_index_star(int x, int y) { return x * WIDTH + y; }

void mettre_a_jour_priorite(TasMinAstar *tas, int node, int nouvelle_priority)
{
    int i = tas->position[node];
    if (i == -1)
        return; // le noeud n'est pas dans le tas

    int old_priority = tas->tab[i].priority;
    tas->tab[i].priority = nouvelle_priority;

    if (nouvelle_priority < old_priority)
    {
        monter_tas(tas, i);
    }
    else if (nouvelle_priority > old_priority)
    {
        descendre_tas(tas, i);
    }
}

int a_star(
    arete *arretes, int nb_ar,
    int dep, int arv,
    int (*heuristique)(int, int, int, int),
    int *chemin) // chemin sera rempli du plus court chemin de dep à arv, -1 si pas trouvé
{

    int dist[NMAX];
    int f_score[NMAX];
    int came_from[NMAX];
    int visited[NMAX] = {0};

    // on met les dist a l'infini avec int_max
    for (int i = 0; i < NMAX; i++)
    {
        dist[i] = INT_MAX;
        f_score[i] = INT_MAX;
        came_from[i] = -1;
    }

    // Initialiser le tas openSet
    TasMinAstar openSet;
    init_tas(&openSet);

    dist[dep] = 0;

    // Coordonnées des noeuds de départ et d'arrivée
    int dep_x = dep / WIDTH, dep_y = dep % WIDTH;
    int arv_x = arv / WIDTH, arv_y = arv % WIDTH;

    f_score[dep] = heuristique(dep_x, dep_y, arv_x, arv_y);
    inserer_tas(&openSet, dep, f_score[dep]);

    while (openSet.taille > 0)
    {
        ElementTas current = extraire_min_tas(&openSet);
        int curr_node = current.node;

        if (visited[curr_node])
            continue;
        visited[curr_node] = 1;

        if (curr_node == arv)
        {
            // Reconstituer le chemin
            int n = 0;
            int tmp = arv;
            while (tmp != -1)
            {
                chemin[n++] = tmp;
                tmp = came_from[tmp];
            }
            // chemin est construit à l'envers (arv -> dep), on inverse
            for (int i = 0; i < n / 2; i++)
            {
                int tmp2 = chemin[i];
                chemin[i] = chemin[n - 1 - i];
                chemin[n - 1 - i] = tmp2;
            }
            chemin[n] = -1; // marqueur de fin de chemin
            return n;       // longueur du chemin
        }

        // Explorer tous les voisins via les arêtes
        for (int i = 0; i < nb_ar; i++)
        {
            int voisin = -1;
            if (arretes[i].x1 * WIDTH + arretes[i].y1 == curr_node)
                voisin = arretes[i].x2 * WIDTH + arretes[i].y2;
            else if (arretes[i].x2 * WIDTH + arretes[i].y2 == curr_node)
                voisin = arretes[i].x1 * WIDTH + arretes[i].y1;

            if (voisin == -1)
                continue;
            if (visited[voisin])
                continue;

            int tentative_gScore = dist[curr_node] + arretes[i].weight;

            if (tentative_gScore < dist[voisin])
            {
                came_from[voisin] = curr_node;
                dist[voisin] = tentative_gScore;

                int vx = voisin / WIDTH, vy = voisin % WIDTH;
                f_score[voisin] = dist[voisin] + heuristique(vx, vy, arv_x, arv_y);

                if (openSet.position[voisin] == -1)
                {
                    inserer_tas(&openSet, voisin, f_score[voisin]);
                }
                else
                {
                    mettre_a_jour_priorite(&openSet, voisin, f_score[voisin]);
                }
            }
        }
    }

    // Pas de chemin trouvé
    chemin[0] = -1;
    return 0;
}
