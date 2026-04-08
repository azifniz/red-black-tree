#include "rbt.h"

int delete_maximum(tree_t **root)
{
    data_t max;

    if (root == NULL || *root == NULL)                                  //if tree is empty
        return FAILURE;

    if (find_maximum(root, &max) == FAILURE)                            // find the maximum value
        return FAILURE; 

    return delete(root, max);                                           // delete the maximum value
}
