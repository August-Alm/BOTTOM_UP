/* ***** ***** */

#include "memory.h"
#include "reduce.h"
#include "malcheck.h"
#include "heap.h"
#include "uplink.h"
#include "leaf.h"
#include "single.h"
#include "branch.h"
#include "node.h"
#include "freenode.h"
#include "upcopy.h"
#include <stdint.h>
#include <stdlib.h>

/* ***** ***** */

#define SINGLE_STACK_MAX 65536

single_t *single_stack;

int32_t top_single_stack;

void single_stack_setup()
{
    single_stack = malloc(sizeof(single_t) * SINGLE_STACK_MAX);
    MALCHECKx(single_stack);
    top_single_stack = -1;
}

void single_stack_free()
{
    free(single_stack);
}

static inline
int single_stack_count()
{
    return top_single_stack + 1;
}

static inline
void single_stack_push(single_t x)
{
    if (top_single_stack < SINGLE_STACK_MAX - 1) {
        single_stack[++top_single_stack] = x;
    }
    else {
        fprintf(stderr, "`single_stack` full.\n");
        memory_free();
        exit(EXIT_FAILURE);
    }
}

static inline
single_t single_stack_pop()
{
    return single_stack[top_single_stack--];
}

static inline
bool single_stack_trypop(single_t *x)
{
    if (top_single_stack >= 0) {
        *x = single_stack[top_single_stack--];
        return true;
    }
    return false;
}

/* ***** ***** */

static
node_t helper
    (node_t nd, enum node_kind knd, node_t argm, uplink_dll_t varpars)
{
    if (knd == LEAF_NODE) return argm;
    branch_t cc = new_branch(get_lchild(nd), get_rchild(nd));
    set_copy(nd, cc);
    upcopy_stack_push(argm, varpars);
    return cc;
}

static
node_t scandown(node_t nd, node_t argm, uplink_dll_t varpars)
{
    node_t dch;
    enum node_kind knd = get_node_kind(nd);
    if (knd == SINGLE_NODE) {
        single_t s = nd;
        node_t ch = get_child(s);        
        knd = get_node_kind(ch);
        single_stack_push(s);
        while (knd == SINGLE_NODE) {
            s = ch;
            ch = get_child(s);
            knd = get_node_kind(ch);
            single_stack_push(s);
        }
        dch = helper(ch, knd, argm, varpars);
    }
    else {
        dch = helper(nd, knd, argm, varpars);
    }
    single_t g;
    while (single_stack_count() > 0) {
        g = single_stack_pop();
        dch = new_single(get_leaf(g), dch);
    }
    return dch;
}

/* ***** ***** */

static
void replace_child(node_t newch, uplink_dll_t oldpars)
{
    if (is_empty(oldpars)) return;
    uplink_t h = get_head(oldpars);
    uplink_t lk = h;
    uplink_t nxt = get_next(lk);
    set_uplink_child(lk, newch);
    while (nxt != -1) {
        lk = nxt;
        nxt = get_next(lk);
        set_uplink_child(lk, newch);
    }
    uplink_dll_t newpars = get_parents(newch);
    uplink_t newh = get_head(newpars);
    if (newh != -1) {
        set_next(lk, newh);
        set_back(newh, get_next_slot(lk));
    }
    set_head(newpars, h);
    set_back(h, newpars);
    init_dll(oldpars);
}

/* ***** ***** */

node_t reduce(branch_t redex)
{
    single_t func = get_lchild(redex);
    node_t argm = get_rchild(redex);
    leaf_t var = get_leaf(func);
    node_t body = get_child(func);
    uplink_dll_t lampars = get_single_parents(func);
    uplink_dll_t varpars = get_leaf_parents(var);

    if (is_empty(varpars)) {
        replace_child(body, get_branch_parents(redex));
        free_node(redex);
        return body;
    }
    
    if (is_lenght_one(lampars)) {
        replace_child(argm, varpars);
        node_t answer = get_child(func);
        replace_child(answer, get_branch_parents(redex));
        unlink(get_rchild_uplink(redex));
        unlink(get_lchild_uplink(redex));
        dehalloc_branch(redex);
        unlink(get_child_uplink(func));
        dehalloc_single(func);
        return answer;
    }

    node_t answer = scandown(body, argm, varpars);

    upcopy();

    clear_caches();
    replace_child(answer, get_branch_parents(redex));
    free_node(redex);
    return answer;
}

/* ***** ***** */

// end of reduce.c