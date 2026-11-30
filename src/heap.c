/* ***** ***** */

#include "memory.h"
#include "malcheck.h"
#include "heap.h"
#include "leaf.h"
#include "single.h"
#include "branch.h"
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

/* ***** ***** */

/* Forward declaration. We use our own heap and address its
 * contents by a 32 bit offset.
 */
int32_t *heap;

/* ***** ***** */

#define HEAP_MAX 1073751824 // 2^30

/* ***** ***** */

int32_t idx_heap;

/* Freed blocks of either kind, chained through their last word. */
static int32_t free_blocks;

/* ***** ***** */

void heap_setup()
{
    heap = malloc(sizeof(int32_t) * HEAP_MAX);
    MALCHECKx(heap);
    idx_heap = 0;
    free_blocks = -1;
}

void heap_clear()
{
    idx_heap = 0;
    free_blocks = -1;
}

void heap_free()
{
    heap_clear();
    free(heap);
}

/* ***** ***** */

static inline
int32_t halloc_block()
{
    int32_t blk = free_blocks;
    if (blk != -1) {
        free_blocks = heap[blk + 7];
        return blk;
    }
    blk = idx_heap;
    if (blk < HEAP_MAX - 8) {
        idx_heap += 8;
        return blk;
    }
    fprintf(stderr, "`heap` full.\n");
    memory_free();
    exit(EXIT_FAILURE);
}

/* ***** ***** */

single_t halloc_single()
{
    int32_t blk = halloc_block();
    heap[blk + 1] = -1;
    heap[blk + 2] = -1;
    return blk + 1;
}

void dehalloc_single(single_t s)
{
    int32_t blk = s - 1;
    heap[blk + 7] = free_blocks;
    free_blocks = blk;
}

/* ***** ***** */

branch_t halloc_branch()
{
    int32_t blk = halloc_block();
    heap[blk] = -1;
    heap[blk + 1] = -1;
    return blk;
}

void dehalloc_branch(branch_t b)
{
    heap[b + 7] = free_blocks;
    free_blocks = b;
}

/* ***** ***** */

// end of heap.c