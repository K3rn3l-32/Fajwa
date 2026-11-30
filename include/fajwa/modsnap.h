#ifndef FAJWA_MODSNAP_H
#define FAJWA_MODSNAP_H

#include <stdint.h>

/* One loaded module, kept in ctx for the duration of a stop. */
typedef struct fj_module_snapshot {
    uint64_t entry, base;
    uint32_t size;
    char name[64];
    char path[260];
} fj_module_snapshot;

#endif
