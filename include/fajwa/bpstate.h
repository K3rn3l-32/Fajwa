#ifndef FAJWA_BPSTATE_H
#define FAJWA_BPSTATE_H

#include <stdint.h>

#define FJ_MAX_BPS 64

typedef struct fj_bp {
    int used;
    int id;
    int type;            /* FJ_BP_SW / FJ_BP_HW / FJ_WP_WRITE / FJ_WP_READ / FJ_WP_ACCESS (target.h) */
    uint64_t addr;
    unsigned len;        /* watched length (1/2/4/8); 1 for breakpoints */
    int enabled;
    int inserted;        /* currently planted in the guest (only while it runs) */
    int failed;          /* the stub refused it */
    char expr[160];      /* as typed, for display */
    char cond[160];      /* condition text, "" = unconditional */
    unsigned hits;
} fj_bp;

#endif
