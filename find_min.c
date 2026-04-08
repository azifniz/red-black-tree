#include "rbt.h"

int find_minimum(tree_t **root, data_t *min)                            //to find the smallest value in the tree
{
    tree_t *temp = NULL;

    if (root == NULL || *root == NULL)                                  //if tree is empty
        return FAILURE;

    temp = *root;

    while (temp->left != NULL)                                          // left traversal
        temp = temp->left;

    *min = temp->data;                                                  //store result
    return SUCCESS;
}
