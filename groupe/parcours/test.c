#include "queue.h"
#include <stdio.h>

int main()
{
    queue *q = queueCreate();
    if (q == NULL)
    {
        printf("Erreur de création de la file.\n");
        return 1;
    }

    printf("Ajout des éléments 10, 20, 30 dans la file...\n");
    queueAdd(q, 10);
    testCircular(q);
    queueAdd(q, 20);
    testCircular(q);
    queueAdd(q, 30);

    printf("Contenu de la file : ");
    queueDisplay(q); // Devrait afficher 10 20 30 (de tail à head)

    printf("Élément en tête (tail) : %d\n", queueGet(q)); // 10
    testCircular(q);
    printf("Retrait d'un élément...\n");
    queueRemove(q);  // Retire 10
    testCircular(q);
    queueDisplay(q); // Devrait afficher 20 30

    printf("Retrait d'un élément...\n");
    queueRemove(q);  // Retire 20
    testCircular(q);
    queueDisplay(q); // Devrait afficher 30

    printf("Retrait d'un élément...\n");
    queueRemove(q);  // Retire 30
    testCircular(q);
    queueDisplay(q); // Devrait afficher "file vide"

    printf("Test si la file est vide : %s\n", queueIsEmpty(q) ? "oui" : "non");

    queueDestroy(q);
    return 0;
}
