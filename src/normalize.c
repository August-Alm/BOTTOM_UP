/* ***** ***** */

#include "malcheck.h"
#include "memory.h"
#include "normalize.h"
#include "uplink.h"
#include "leaf.h"
#include "single.h"
#include "branch.h"
#include "node.h"
#include "reduce.h"
#include <stdio.h>
#include <stdlib.h>

/* ***** ***** */

/* Branches whose left child is being normalised. */
#define NORM_STACK_MAX 65536

branch_t *norm_stack;

int32_t top_norm_stack;

void norm_stack_setup()
{
    norm_stack = malloc(sizeof(branch_t) * NORM_STACK_MAX);
    MALCHECKx(norm_stack);
    top_norm_stack = -1;
}

void norm_stack_free()
{
    free(norm_stack);
}

static inline
int norm_stack_count()
{
    return top_norm_stack + 1;
}

static inline
void norm_stack_push(branch_t b)
{
    if (top_norm_stack < NORM_STACK_MAX - 1) {
        norm_stack[++top_norm_stack] = b;
    }
    else {
        fprintf(stderr, "`norm_stack` full.\n");
        memory_free();
        abort();
    }
}

static inline
branch_t norm_stack_pop()
{
    return norm_stack[top_norm_stack--];
}

/* ***** ***** */

static inline
branch_t is_redex(node_t nd)
{
    if (get_node_kind(nd) != BRANCH_NODE) return -1;
    if (get_node_kind(get_lchild(nd)) != SINGLE_NODE) return -1;
    return nd;
}

/* ***** ***** */

/* A parent for the root: without one, reducing a root redex can free its
 * own result.
 */
static
single_t hold_root(node_t nd)
{
    single_t h = halloc_single();
    set_child(h, nd);
    add_to_parents(get_child_uplink(h), nd);
    return h;
}

static
node_t release_root(single_t h)
{
    node_t nd = get_child(h);
    unlink(get_child_uplink(h));
    dehalloc_single(h);
    return nd;
}

/* ***** ***** */

void normalize_wh(node_t *nd)
{
    single_t h = hold_root(*nd);
    branch_t b = is_redex(*nd);
    while (b != -1) {
        b = is_redex(reduce(b));
    }
    *nd = release_root(h);
}

/* ***** ***** */

void normalize_iter(node_t *node)
{
    single_t h = hold_root(*node);
    node_t nd = *node;

    while (true) {
        switch (get_node_kind(nd)) {
        case SINGLE_NODE:
            nd = get_child(nd);
            break;
        case BRANCH_NODE:
            norm_stack_push(nd);
            nd = get_lchild(nd);
            break;
        default: { // LEAF_NODE:
            if (norm_stack_count() == 0) {
                *node = release_root(h);
                return;
            }
            branch_t b = norm_stack_pop();
            if (get_node_kind(get_lchild(b)) == SINGLE_NODE) nd = reduce(b);
            else nd = get_rchild(b);
            break;
        }
        }
    }
}

/* ***** ***** */

node_t loop(node_t root, node_t nd)
{
    switch (get_node_kind(nd)) {
    case SINGLE_NODE:
        return loop(root, get_child(nd));
    case BRANCH_NODE: {
        node_t lch = get_lchild(nd);
        node_t new = loop(lch, lch);
        switch (get_node_kind(new)) {
        case SINGLE_NODE: {
            node_t red = reduce(nd);
            if (nd == root) return loop(red, red);
            else return loop(root, red);
        }
        default:
            return loop(root, get_rchild(nd));
        }
    }
    default: // LEAF
        return root;
    }
}

static
void norm_rec(node_t *nd)
{
    //*nd = loop(*nd, *nd);
    switch (get_node_kind(*nd)) {
        case LEAF_NODE:
            return;
        case SINGLE_NODE: {
            node_t ch = get_child(*nd);
            norm_rec(&ch);
            break;
        }
        case BRANCH_NODE : {
            branch_t b = *nd;
            node_t lch = get_lchild(b);
            norm_rec(&lch);
            if (get_node_kind(lch) == SINGLE_NODE) {
                *nd = reduce(b);
                norm_rec(nd);
            }
            else {
                node_t rch = get_rchild(b);
                norm_rec(&rch);
            }
            break;
        }
    }
}

void normalize_rec(node_t *nd)
{
    single_t h = hold_root(*nd);
    norm_rec(nd);
    *nd = release_root(h);
}

/* ***** ***** */

void normalize(node_t *nd)
{
    normalize_iter(nd);
}

/* ***** ***** */

// end of normalize.c