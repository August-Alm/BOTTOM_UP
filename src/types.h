/* ***** ***** */

#ifndef TYPES_H
#define TYPES_H

/* ***** ***** */

#include <stdint.h>

/* ***** ***** */

typedef int32_t address_t;

/* ***** ***** */

/* Every block is 8 words and starts at a multiple of 8:
 *
 *   offset   branch         single
 *     0      parents        leaf name id
 *     1      cache          single parents
 *     2      left child     leaf parents
 *     3      left next      child
 *     4      left back      next
 *     5      right child    back
 *     6      right next
 *     7      right back
 *
 * A node is addressed by its parents slot and an uplink by its child slot,
 * so the low bits of a pointer are its node_kind or uplink_rel.
 */

enum node_kind {
    BRANCH_NODE = 0,
    SINGLE_NODE = 1,
    LEAF_NODE = 2
};

typedef int32_t node_t;

/* ***** ***** */

enum uplink_rel {
    LCHILD_REL = 2,
    CHILD_REL = 3,
    RCHILD_REL = 5
};

typedef int32_t uplink_t;

/* ***** ***** */

typedef int32_t uplink_dll_t;

/* ***** ***** */

typedef int32_t leaf_t;

/* ***** ***** */

typedef int32_t single_t;

/* ***** ***** */

typedef int32_t branch_t;

/* ***** ***** */

#endif // TYPES_H
