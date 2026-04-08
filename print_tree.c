#include "rbt.h"

//inorder traversal (left >> right ) because it prints the tree in sorted order

void print_tree(tree_t *root)
{
    if (root == NULL)                                               //base case
        return;

    print_tree(root->left);                                         //left traversal

    if (root->color == RED)
        printf("(%d)--(RED->0) ", root->data);
    else
        printf("(%d)--(BLACK->1) ", root->data);

    print_tree(root->right);                                        //right traversal
}

