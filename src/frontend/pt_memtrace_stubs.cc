/* Stub definitions for symbols only defined in frontend/pt_memtrace/ when
 * SCARAB_ENABLE_PT_MEMTRACE is not set. Guards ensure no duplicate symbols
 * if someone later enables the pt_memtrace build. */

#ifndef ENABLE_PT_MEMTRACE

#include "globals/global_defs.h"
#include "globals/global_types.h"

Flag    roi_dump_began = FALSE;
Counter roi_dump_ID    = 0;

extern "C" Flag buf_map_find(uns /*proc_id*/, Addr /*line_addr*/) {
  return FALSE;
}

#endif /* ENABLE_PT_MEMTRACE */
