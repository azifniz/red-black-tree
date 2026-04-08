#include "rbt.h"

int find_maximum(tree_t **root, data_t *max)                                //to find the largest value in the tree
{
    tree_t *temp = NULL;

    if (root == NULL || *root == NULL)                                      // if tree is empty
        return FAILURE;

    temp = *root;

    while (temp->right != NULL)                                             //traverse right
        temp = temp->right;

    *max = temp->data;                                                      // storing the result
    return SUCCESS;
}
