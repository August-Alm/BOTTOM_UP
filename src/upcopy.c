/* ***** ***** */

#include "memory.h"
#include "malcheck.h"
#include "upcopy.h"
#include "heap.h"
#include "uplink.h"
#include "leaf.h"
#include "single.h"
#include "branch.h"
#include "node.h"
#include "freenode.h"
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

/* ***** ***** */

struct ucarg {
    node_t node;
    uplink_dll_t uplinks;
};

#define UPCOPY_STACK_MAX 65536

struct ucarg *upcopy_stack;

int32_t top_upcopy_stack;

void upcopy_stack_setup()
{
    upcopy_stack = malloc(sizeof(struct ucarg) * UPCOPY_STACK_MAX);
    MALCHECKx(upcopy_stack);
    top_upcopy_stack = -1;
}

void upcopy_stack_free()
{
    free(upcopy_stack);
}

int upcopy_stack_count()
{
    return top_upcopy_stack + 1;
}

void upcopy_stack_push(node_t newch, uplink_dll_t pars)
{
    if (top_upcopy_stack < UPCOPY_STACK_MAX - 1) {
        upcopy_stack[++top_upcopy_stack] =
            (struct ucarg) {.node = newch, .uplinks = pars};
    }
    else {
        fprintf(stderr, "`upcopy_stack` full.\n");
        memory_free();
        exit(EXIT_FAILURE);
    }
}

struct ucarg upcopy_stack_pop()
{
    return upcopy_stack[top_upcopy_stack--];
}

bool upcopy_stack_trypop(node_t *nd, uplink_dll_t *lks)
{
    if (top_upcopy_stack >= 0) {
        struct ucarg uca = upcopy_stack[top_upcopy_stack--];
        *nd = uca.node;
        *lks = uca.uplinks;
        return true;
    }
    return false;
}

/* ***** ***** */

single_t new_single(leaf_t oldvar, node_t body)
{
    single_t s = halloc_single();
    init_single(s, get_leaf_name_id(oldvar));
    set_child(s, body);
    add_to_parents(get_child_uplink(s), body);
    upcopy_stack_push(get_leaf(s), get_leaf_parents(oldvar));
    return s;
}

/* ***** ***** */

branch_t new_branch(node_t func, node_t argm)
{
    branch_t b = halloc_branch();
    set_lchild(b, func);
    set_rchild(b, argm);
    return b;
}

/* ***** ***** */

/* Copied branches, chained through the cache slots of their copies. */
static branch_t trail = -1;

void set_copy(branch_t b, branch_t cc)
{
    set_cache(b, cc);
    set_cache(cc, trail);
    trail = b;
}

void clear_caches()
{
    branch_t b = trail;
    while (b != -1) {
        branch_t cc = get_cache(b);
        branch_t nxt = get_cache(cc);
        clear_cache(b);
        clear_cache(cc);
        add_to_parents(get_lchild_uplink(cc), get_lchild(cc));
        add_to_parents(get_rchild_uplink(cc), get_rchild(cc));
        b = nxt;
    }
    trail = -1;
}

/* ***** ***** */

void upcopy()
{
    node_t newch = -1;
    uplink_dll_t pars = -1;
    while (upcopy_stack_trypop(&newch, &pars)) {
        uplink_t lk = get_head(pars);
        while (lk != -1) {
            uplink_t nxt = get_next(lk);
            node_t nd = -1;
            uplink_dll_t ndpars = -1;
            switch (get_rel(lk)) {

            case CHILD_REL: {
                single_t s = get_child_uplink_owner(lk);
                nd = new_single(get_leaf(s), newch);
                ndpars = get_single_parents(s);
                break;
            }
            case LCHILD_REL: {
                branch_t b = get_lchild_uplink_owner(lk);
                branch_t cc = get_cache(b);
                if (cc == -1) {
                    nd = new_branch(newch, get_rchild(b));
                    set_copy(b, nd);
                    ndpars = get_branch_parents(b);
                }
                else {
                    set_lchild(cc, newch);
                }
                break;
            }
            case RCHILD_REL: {
                branch_t b = get_rchild_uplink_owner(lk);
                branch_t cc = get_cache(b);
                if (cc == -1) {
                    nd = new_branch(get_lchild(b), newch);
                    set_copy(b, nd);
                    ndpars = get_branch_parents(b);
                }
                else {
                    set_rchild(cc, newch);
                }
                break;
            }
            }
            if (nd == -1) {
                lk = nxt;
            }
            else if (nxt == -1) {
                /* Last parent: continue upwards without going through the stack. */
                newch = nd;
                lk = get_head(ndpars);
            }
            else {
                upcopy_stack_push(nd, ndpars);
                lk = nxt;
            }
        }
    }
}

/* ***** ***** */

// end of upcopy.c