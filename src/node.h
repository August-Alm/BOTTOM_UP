/* ***** ***** */

#ifndef NODE_H
#define NODE_H

/* ***** ***** */

#include "forceinline.h"
#include "types.h"
#include "heap.h"
#include "leaf.h"
#include "single.h"
#include "branch.h"

/* ***** ***** */

FORCEINLINE
enum node_kind get_node_kind(node_t nd)
{
    return nd & 7;
}

/* A node is addressed by its parents slot. */
FORCEINLINE
uplink_dll_t get_parents(node_t nd)
{
    return nd;
}

FORCEINLINE
void init_parents(node_t nd)
{
    init_dll(get_parents(nd));
}

FORCEINLINE
void add_to_parents(uplink_t lk, node_t nd)
{
    append(get_parents(nd), lk);
}

/* ***** ***** */

#endif // NODE_H