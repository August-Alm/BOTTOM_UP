/* ***** ***** */

#include "uplink.h"

/* ***** ***** */

extern
enum uplink_rel get_rel(uplink_t lk);

extern
uplink_t get_next(uplink_t lk);

extern
void set_next(uplink_t lk, uplink_t nxt);

extern
uplink_dll_t get_next_slot(uplink_t lk);

extern
uplink_dll_t get_back(uplink_t lk);

extern
void set_back(uplink_t lk, uplink_dll_t slot);

extern
node_t get_node(uplink_t lk);

extern
void set_uplink_child(uplink_t lk, node_t ch);

/* ***** ***** */

extern
uplink_t get_head(uplink_dll_t lks);

extern
void set_head(uplink_dll_t lks, uplink_t h);

extern
void init_dll(uplink_dll_t lks);

extern
struct uplink_dll empty_dll();

extern
bool is_empty(uplink_dll_t lks);

extern
bool is_length_one(uplink_dll_t lks);

extern
void append(uplink_dll_t lks, uplink_t lk);

extern
void unlink(uplink_t lk);

extern
void iter_dll(uplink_action_t act, uplink_dll_t lks);

/* ***** ***** */

// end of uplink.c