#include "rbt.h"

int search(tree_t *root, data_t item)
{
    while (root != NULL)                                                //traverse the tree
    {
        if (item == root->data)                                         //found
            return SUCCESS;
        else if (item < root->data)                                     // left traverse
            root = root->left;
        else                                                            // right traversal
            root = root->right;
    }

    return FAILURE;
}
