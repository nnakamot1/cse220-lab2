/*
 * miss_3c.h — 3C (Compulsory / Capacity / Conflict) dcache miss classifier.
 *
 * Call miss_3c_init()  once per proc_id from init_dcache_stage().
 * Call miss_3c_hit()   on every on-path dcache HIT  (updates FA LRU state).
 * Call miss_3c_miss()  exactly where DCACHE_MISS_ONPATH is counted inside
 *                      dcache_cacheline_miss() — this classifies the miss and
 *                      increments the appropriate stat.
 *
 * Separating hit/miss calls ensures the 3C counts match DCACHE_MISS_ONPATH
 * exactly (WAITMEM retries and store-buffer hits are excluded).
 */

#ifndef __MISS_3C_H__
#define __MISS_3C_H__

#include "globals/global_defs.h"
#include "globals/global_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Call once from init_dcache_stage() — num_lines = dcache_size / line_size. */
void miss_3c_init(uns8 proc_id, uns num_lines);

/* Call on every on-path dcache HIT to maintain FA LRU state. */
void miss_3c_hit(uns8 proc_id, Addr line_addr);

/* Call on every on-path dcache MISS that fires DCACHE_MISS_ONPATH.
 * Classifies the miss and increments DCACHE_MISS_COMPULSORY / _CAPACITY /
 * _CONFLICT. */
void miss_3c_miss(uns8 proc_id, Addr line_addr);

#ifdef __cplusplus
}
#endif

#endif /* __MISS_3C_H__ */
