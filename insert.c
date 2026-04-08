#include "rbt.h"

/* Helper to check color */
static int is_red(tree_t *node)
{
    if (node == NULL)
        return BLACK;
    return node->color;
}

/* Left rotation */
static tree_t *rotate_left(tree_t *h)
{
    tree_t *x = h->right;
    h->right = x->left;
    x->left = h;

    x->color = h->color;
    h->color = RED;

    return x;
}

/* Right rotation */
static tree_t *rotate_right(tree_t *h)
{
    tree_t *x = h->left;
    h->left = x->right;
    x->right = h;

    x->color = h->color;
    h->color = RED;

    return x;
}

/* Color flip */
static void flip_colors(tree_t *h)
{
    h->color = RED;
    h->left->color = BLACK;
    h->right->color = BLACK;
}

/* Recursive RB insert */
static tree_t *rb_insert(tree_t *h, data_t item, int *status)
{
    if (h == NULL)
    {
        tree_t *new = malloc(sizeof(tree_t));
        if (!new)
        {
            *status = FAILURE;
            return NULL;
        }

        new->data = item;
        new->left = NULL;
        new->right = NULL;
        new->color = RED;
        *status = SUCCESS;
        return new;
    }

    if (item < h->data)
        h->left = rb_insert(h->left, item, status);
    else if (item > h->data)
        h->right = rb_insert(h->right, item, status);
    else
    {
        *status = FAILURE;
        return h;
    }

    /* ---- RB FIXES ---- */

    /* Case 2 & 3 */
    if (is_red(h->right) && !is_red(h->left))
        h = rotate_left(h);

    /* Case 3 */
    if (is_red(h->left) && is_red(h->left->left))
        h = rotate_right(h);

    /* Case 1 */
    if (is_red(h->left) && is_red(h->right))
        flip_colors(h);

    return h;
}

/* Public insert */
int insert(tree_t **root, data_t item)
{
    int status = SUCCESS;

    *root = rb_insert(*root, item, &status);

    if (*root)
        (*root)->color = BLACK;   /* Root rule */

    return status;
}
