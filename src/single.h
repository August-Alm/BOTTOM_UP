/* ***** ***** */

#ifndef SINGLE_H
#define SINGLE_H

/* ***** ***** */

#include "types.h"
#include "heap.h"
#include "uplink.h"
#include "leaf.h"
#include "forceinline.h"
#include <stdint.h>

/* ***** ***** */

FORCEINLINE
leaf_t get_leaf(single_t s)
{
    return s + 1;
}

FORCEINLINE
node_t get_child(single_t s)
{
    return heap[s + 2];
}

FORCEINLINE
void set_child(single_t s, node_t ch)
{
    heap[s + 2] = ch;
}

FORCEINLINE
uplink_t get_child_uplink(single_t s)
{
    return s + 2;
}

FORCEINLINE
single_t get_child_uplink_owner(uplink_t lk)
{
    return lk - 2;
}

FORCEINLINE
uplink_dll_t get_single_parents(single_t s)
{
    return s;
}

FORCEINLINE
void init_single(single_t s, int32_t nid)
{
    set_leaf_name_id(get_leaf(s), nid);
}

/* ***** ***** */

#endif // SINGLE_H