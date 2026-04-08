
#include "rbt.h"

/* ---------- Helper functions ---------- */

static int is_red(tree_t *node)
{
    return (node != NULL && node->color == RED);
}

static tree_t *rotate_left(tree_t *h)
{
    tree_t *x = h->right;
    h->right = x->left;
    x->left = h;

    x->color = h->color;
    h->color = RED;

    return x;
}

static tree_t *rotate_right(tree_t *h)
{
    tree_t *x = h->left;
    h->left = x->right;
    x->right = h;

    x->color = h->color;
    h->color = RED;

    return x;
}

static void flip_colors(tree_t *h)
{
    h->color = !h->color;
    if (h->left)
        h->left->color = !h->left->color;
    if (h->right)
        h->right->color = !h->right->color;
}

static tree_t *move_red_left(tree_t *h)
{
    flip_colors(h);

    if (is_red(h->right->left))
    {
        h->right = rotate_right(h->right);
        h = rotate_left(h);
        flip_colors(h);
    }
    return h;
}

static tree_t *move_red_right(tree_t *h)
{
    flip_colors(h);

    if (is_red(h->left->left))
    {
        h = rotate_right(h);
        flip_colors(h);
    }
    return h;
}

static tree_t *fix_up(tree_t *h)
{
    if (is_red(h->right))
        h = rotate_left(h);

    if (is_red(h->left) && is_red(h->left->left))
        h = rotate_right(h);

    if (is_red(h->left) && is_red(h->right))
        flip_colors(h);

    return h;
}

static tree_t *delete_min_node(tree_t *h)
{
    if (h->left == NULL)
    {
        free(h);
        return NULL;
    }

    if (!is_red(h->left) && !is_red(h->left->left))
        h = move_red_left(h);

    h->left = delete_min_node(h->left);
    return fix_up(h);
}

/* ---------- Recursive delete ---------- */

static tree_t *rb_delete(tree_t *h, data_t item, int *status)
{
    if (item < h->data)
    {
        if (h->left)
        {
            if (!is_red(h->left) && !is_red(h->left->left))
                h = move_red_left(h);

            h->left = rb_delete(h->left, item, status);
        }
    }
    else
    {
        if (is_red(h->left))
            h = rotate_right(h);

        if (item == h->data && h->right == NULL)
        {
            free(h);
            *status = SUCCESS;
            return NULL;
        }

        if (h->right)
        {
            if (!is_red(h->right) && !is_red(h->right->left))
                h = move_red_right(h);

            if (item == h->data)
            {
                tree_t *temp = h->right;
                while (temp->left)
                    temp = temp->left;

                h->data = temp->data;
                h->right = delete_min_node(h->right);
                *status = SUCCESS;
            }
            else
                h->right = rb_delete(h->right, item, status);
        }
    }

    return fix_up(h);
}

/* ---------- Public delete ---------- */

int delete(tree_t **root, data_t item)
{
    int status = FAILURE;

    if (root == NULL || *root == NULL)
        return FAILURE;

    *root = rb_delete(*root, item, &status);

    if (*root)
        (*root)->color = BLACK;

    return status;
}
