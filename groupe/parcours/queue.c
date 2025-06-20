#include "queue.h"
#include <stdio.h>
#include <stdlib.h>

queue *queueCreate() {
  queue *q = (queue *)malloc(sizeof(queue));
  if (q == NULL) {
    perror("problème d'allocution");
    return NULL;
  }
  q->size = 0;
  q->head = NULL;
  q->tail = NULL;
  return q;
}

int queueIsEmpty(queue *q) {
  if (q->size == 0) {
    return 1;
  }
  return 0;
}

void queueAdd(queue *q, int v) {
  queue_element *elt = (queue_element *)malloc(sizeof(queue_element));
  if (elt == NULL) {
    printf("pb d'allocution");
  } else {
    elt->value = v;
    if (queueIsEmpty(q)) {
      elt->previous = NULL;
      q->head = elt;
      q->tail = elt;
      elt->next = elt;
      q->size = 1;
    } else {
      q->size = q->size + 1;
      elt->next = q->head;
      elt->previous = NULL;
      q->head->previous = elt;
      q->head = elt;
      q->tail->next = q->head;
    }
  }
}

int queueGet(queue *q) {
  if (queueIsEmpty(q)) {
    return -1;
  }
  return q->tail->value;
}

void queueRemove(queue *q) {
  if (!queueIsEmpty(q)) {
    queue_element *elt = q->tail;
    q->tail = q->tail->previous;
    q->size = q->size - 1;
    if (q->size == 0) {
      q->head = NULL;
    } else {
      q->tail->next = q->head;
    }
    free(elt);
  }
}

void queueDestroy(queue *q) {
  if (q != NULL) {
    queue_element *elt = q->tail;
    while (elt != NULL) {
      queue_element *tmp = elt;
      elt = elt->previous;
      free(tmp);
    }
    free(q);
  }
}

int queueSize(queue *q) { return q->size; }

void queueDisplay(queue *q) {
  if (queueIsEmpty(q)) {
    printf("file vide \n");
  } else {
    queue_element *elt = q->tail;
    while (elt != NULL) {
      printf("%d ", elt->value);
      elt = elt->previous;
    }
    printf("\n");
  }
}

void testCircular(queue *q) {
  if (queueIsEmpty(q)) {
    printf("file vide\n");
    return;
  }

  if (q->tail->next == q->head) {
    printf("✅ La file est bien circulaire (tail->next == head)\n");
  } else {
    printf("❌ La file n'est pas circulaire (tail->next != head)\n");
  }
}
