#include "tas_star.h"
#include <stdlib.h>
#include <stdio.h>

int parent_tas(int i) { return (i - 1) / 2; }
int gauche_tas(int i) { return 2 * i + 1; }
int droite_tas(int i) { return 2 * i + 2; }

void echanger_element(TasMinAstar *tas, int i, int j)
{
    ElementTas temp = tas->tab[i];
    tas->tab[i] = tas->tab[j];
    tas->tab[j] = temp;

    // mettre à jour les positions
    tas->position[tas->tab[i].node] = i;
    tas->position[tas->tab[j].node] = j;
}

void monter_tas(TasMinAstar *tas, int i)
{
    while (i > 0 && tas->tab[parent_tas(i)].priority > tas->tab[i].priority)
    {
        echanger_element(tas, i, parent_tas(i));
        i = parent_tas(i);
    }
}

void descendre_tas(TasMinAstar *tas, int i)
{
    int min = i;
    int g = gauche_tas(i);
    int d = droite_tas(i);

    if (g < tas->taille && tas->tab[g].priority < tas->tab[min].priority)
        min = g;
    if (d < tas->taille && tas->tab[d].priority < tas->tab[min].priority)
        min = d;
    if (min != i)
    {
        echanger_element(tas, i, parent_tas(i));

        descendre_tas(tas, min);
    }
}

void inserer_tas(TasMinAstar *tas, int node, int priority)
{
    if (tas->taille >= TAS_TAILLE_MAX)
    {
        printf("Erreur : tas plein.\n");
        return;
    }
    int i = tas->taille;
    tas->tab[i].node = node;
    tas->tab[i].priority = priority;
    tas->position[node] = i;
    tas->taille++;
    monter_tas(tas, i);
}

ElementTas extraire_min_tas(TasMinAstar *tas)
{
    if (tas->taille <= 0)
    {
        printf("Erreur : tas vide.\n");
        exit(EXIT_FAILURE);
    }
    ElementTas min_val = tas->tab[0];
    tas->position[min_val.node] = -1;

    tas->taille--;
    tas->tab[0] = tas->tab[tas->taille];
    tas->position[tas->tab[0].node] = 0;

    descendre_tas(tas, 0);
    return min_val;
}

void init_tas(TasMinAstar *tas)
{
    tas->taille = 0;
    for (int i = 0; i < TAS_TAILLE_MAX; i++)
    {
        tas->position[i] = -1;
    }
}