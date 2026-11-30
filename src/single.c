/* ***** ***** */

#include "single.h"

/* ***** ***** */

extern
leaf_t get_leaf(single_t s);

extern
node_t get_child(single_t s);

extern
void set_child(single_t s, node_t ch);

extern
uplink_t get_child_uplink(single_t s);

extern
single_t get_child_uplink_owner(uplink_t lk);

extern
uplink_dll_t get_single_parents(single_t s);

extern
void init_single(single_t s, int32_t nid);

/* ***** ***** */

// end of single.c