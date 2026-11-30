/* ***** ***** */

#ifndef LEAF_H
#define LEAF_H

/* ***** ***** */

#include "types.h"
#include "heap.h"
#include "uplink.h"
#include "forceinline.h"

/* ***** ***** */

FORCEINLINE
int32_t get_leaf_id(leaf_t l)
{
    return l;
}

FORCEINLINE
int32_t get_leaf_name_id(leaf_t l)
{
    return heap[l - 2];
}

char *get_leaf_name(leaf_t l);

FORCEINLINE
void set_leaf_name_id(leaf_t l, int32_t nid)
{
    heap[l - 2] = nid;
}

FORCEINLINE
uplink_dll_t get_leaf_parents(leaf_t l)
{
    return l;
}

/* ***** ***** */

#endif // LEAF_H
