/* ***** ***** */

#ifndef UPLINK_H
#define UPLINK_H

/* ***** ***** */

#include "forceinline.h"
#include "types.h"
#include "heap.h"
#include <stdbool.h>

/* ***** ***** */

FORCEINLINE
enum uplink_rel get_rel(uplink_t lk)
{
    return lk & 7;
}

FORCEINLINE
uplink_t get_next(uplink_t lk)
{
    return heap[lk + 1];
}

FORCEINLINE
void set_next(uplink_t lk, uplink_t nxt)
{
    heap[lk + 1] = nxt;
}

FORCEINLINE
uplink_dll_t get_next_slot(uplink_t lk)
{
    return lk + 1;
}

/* The slot that points at this uplink: a head slot, or the next slot of
 * the preceding uplink.
 */
FORCEINLINE
uplink_dll_t get_back(uplink_t lk)
{
    return heap[lk + 2];
}

FORCEINLINE
void set_back(uplink_t lk, uplink_dll_t slot)
{
    heap[lk + 2] = slot;
}

FORCEINLINE
node_t get_node(uplink_t lk)
{
    return get_rel(lk) == RCHILD_REL ? lk - 5 : lk - 2;
}

/* An uplink is addressed by its child slot. */
FORCEINLINE
void set_uplink_child(uplink_t lk, node_t ch)
{
    heap[lk] = ch;
}

/* ***** ***** */

FORCEINLINE
uplink_t get_head(uplink_dll_t lks)
{
    return heap[lks];
}

FORCEINLINE
void set_head(uplink_dll_t lks, uplink_t h)
{
    heap[lks] = h;
}

FORCEINLINE
void init_dll(uplink_dll_t lks)
{
    heap[lks] = -1;
}

FORCEINLINE
bool is_empty(uplink_dll_t lks)
{
    return heap[lks] == -1;
}

FORCEINLINE
bool is_length_one(uplink_dll_t lks)
{
    uplink_t h = get_head(lks);
    if (h == -1) return 0;
    h = get_next(h);
    return h == -1;
}

FORCEINLINE
void append(uplink_dll_t lks, uplink_t lk)
{
    uplink_t h = get_head(lks);
    set_next(lk, h);
    set_back(lk, lks);
    if (h != -1) set_back(h, get_next_slot(lk));
    set_head(lks, lk);
}

/* The next and back fields of an unlinked uplink are left stale; append
 * overwrites both.
 */
FORCEINLINE
void unlink(uplink_t lk)
{
    uplink_t nxt = get_next(lk);
    uplink_dll_t back = get_back(lk);
    set_head(back, nxt);
    if (nxt != -1) set_back(nxt, back);
}

typedef void (*uplink_action_t)(uplink_t);

FORCEINLINE
void iter_dll(uplink_action_t act, uplink_dll_t lks)
{
    uplink_t lk = get_head(lks);
    if (lk == -1) return;
    uplink_t nxt = -1;
    while (lk != -1) {
        (*act)(lk);
        nxt = get_next(lk);
        lk = nxt;
    }
}

/* ***** ***** */

#endif // UPLINK_H