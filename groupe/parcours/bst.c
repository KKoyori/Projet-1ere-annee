#include "bst.h"
#include <stdio.h>
#include <stdlib.h>

struct bst *bstCreateNode(int key) {
  struct bst *ABR = (struct bst *)malloc(sizeof(struct bst));
  if (ABR == NULL) {
    printf("problème d'allocation mémoire\n");
    return 0;
  }
  ABR->left = NULL;
  ABR->right = NULL;
  ABR->key = key;
  return ABR;
}

void bstInorderTraversal2(struct bst *root) {
  if (root->left != NULL) {
    bstInorderTraversal2(root->left);
  }
  printf("%d ", root->key);
  if (root->right != NULL) {
    bstInorderTraversal2(root->right);
  }
}

void bstInorderTraversal(struct bst *root) {
  bstInorderTraversal2(root);
  printf("\n");
}

struct bst *bstInsert(struct bst *root, int key) {
  if (root == NULL) {
    return bstCreateNode(key);
  } else if (key < root->key) {
    if (root->left == NULL) {
      root->left = bstCreateNode(key);
    } else {
      root->left = bstInsert(root->left, key);
    }
  } else {
    if (root->right == NULL) {
      root->right = bstCreateNode(key);
    } else {
      root->right = bstInsert(root->right, key);
    }
  }
  return root;
}

struct bst *bstMinValue(struct bst *root) {
  struct bst *node = root->right;
  while (node->left != NULL) {
    node = node->left;
  }
  root->key = node->key;
  return root;
}

struct bst *bstDelete(struct bst *root, int key) {
  if (root == NULL) {
    return NULL;
  } else if (key < root->key) {
    root->left = bstDelete(root->left, key);
  } else if (key > root->key) {
    root->right = bstDelete(root->right, key);
  } else { // on a trouvé le noeud à supprimer
    if (root->left == NULL && root->right == NULL) {
      free(root);
      return NULL;
    } else if (root->left == NULL) {
      struct bst *temp = root->right;
      free(root);
      return temp;
    } else if (root->right == NULL) {
      struct bst *temp = root->left;
      free(root);
      return temp;
    } else {
      bstMinValue(root);
      root->right = bstDelete(root->right, root->key);
    }
  }
  return root;
}

void bstFree(struct bst *root) {
  if (root->left != NULL) {
    bstFree(root->left);
  }
  if (root->right != NULL) {
    bstFree(root->right);
  }
  free(root);
}

void bstDisplay(struct bst *root) {
  if (root != NULL) {
    printf("%d ", root->key);
    printf("[");
    if (root->left != NULL) {
      bstDisplay(root->left);
    }
    printf("] [");
    if (root->right != NULL) {
      bstDisplay(root->right);
    }
    printf("] ");
  }
}
