#ifndef FAJWA_SYMSTATE_H
#define FAJWA_SYMSTATE_H

#include "fajwa/pe.h"
#include "fajwa/symfetch.h"

struct fj_pdb;

#define FJ_MAX_SYMMODS 48

/* One module whose symbols we tried to load. */
typedef struct fj_symmod {
    char name[64];        /* short name used in "name!symbol" ("nt", "hal", "ndis") */
    uint64_t base;
    uint32_t size;
    fj_pdb_id id;
    int have_id;
    struct fj_pdb *pdb;   /* NULL if not loaded */
    int tried;            /* a load was attempted (successful or not) */
    char why[900];        /* why it failed */
    char path[512];       /* the PDB file in use */
} fj_symmod;

#endif
