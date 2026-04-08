//function to delete the 
#include "rbt.h"

int delete_minimum(tree_t **root)
{
    data_t min;

    if (root == NULL || *root == NULL)                                  //if tree is empty
        return FAILURE;

    if (find_minimum(root, &min) == FAILURE)                            //Find minimum value
        return FAILURE;

    return delete(root, min);                                           // Delete the minimum value 
}
