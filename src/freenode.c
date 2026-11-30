/* ***** ***** */

#include "memory.h"
#include "freenode.h"
#include "malcheck.h"
#include "heap.h"
#include "uplink.h"
#include "leaf.h"
#include "single.h"
#include "branch.h"
#include "node.h"
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

/* ***** ***** */

#define FREE_STACK_MAX 65536

node_t *free_stack;

int32_t top_free_stack;

void free_stack_setup()
{
    free_stack = malloc(sizeof(node_t) * FREE_STACK_MAX);
    MALCHECKx(free_stack);
    top_free_stack = -1;
}

void free_stack_free()
{
    free(free_stack);
}

int free_stack_count()
{
    return top_free_stack + 1;
}

void free_stack_push(node_t x)
{
    if (top_free_stack < FREE_STACK_MAX - 1) {
        free_stack[++top_free_stack] = x;
    }
    else {
        fprintf(stderr, "`free_stack` full.\n");
        free(free_stack);
        memory_free();
        exit(EXIT_FAILURE);
    }
}

node_t free_stack_pop()
{
    return free_stack[top_free_stack--];
}

bool free_stack_trypop(node_t *x)
{
    if (top_free_stack >= 0) {
        *x = free_stack[top_free_stack--];
        return true;
    }
    return false;
}

/* ***** ***** */

void free_node(node_t nd)
{
    free_stack_push(nd);
    while (free_stack_trypop(&nd)) {
        switch (get_node_kind(nd)) {

        case LEAF_NODE:
            break;
        case SINGLE_NODE: {
            node_t ch = get_child(nd);
            unlink(get_child_uplink(nd));
            if (is_empty(get_parents(ch))) free_stack_push(ch);
            dehalloc_single(nd);
            break;
        }
        case BRANCH_NODE: {
            node_t lch = get_lchild(nd);
            node_t rch = get_rchild(nd);
            /* Check after each removal: lch and rch may be the same node. */
            unlink(get_lchild_uplink(nd));
            if (is_empty(get_parents(lch))) free_stack_push(lch);
            unlink(get_rchild_uplink(nd));
            if (is_empty(get_parents(rch))) free_stack_push(rch);
            dehalloc_branch(nd);
            break;
        }
        }
    }
}

/* ***** ***** */

// end of freenode.c