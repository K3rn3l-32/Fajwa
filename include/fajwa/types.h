#ifndef FAJWA_TYPES_H
#define FAJWA_TYPES_H

#include "fajwa/kernel.h"
#include "fajwa/mmu.h"
#include "fajwa/winoffsets.h"
#include "fajwa/bpstate.h"
#include "fajwa/modsnap.h"
#include "fajwa/objmodel.h"
#include "fajwa/symstate.h"
#include "fajwa/target.h"

#include <stdio.h>

/* Debugger context. No globals anywhere: later milestones add the MMU,
 * kernel and symbol state here. */
typedef struct fj_ctx fj_ctx;
struct fj_pcache_entry;
typedef int (*fj_sym_lookup_fn)(fj_ctx *ctx, const char *name, uint64_t *addr);
/* Pseudo-registers such as $pid, $tid, $thread, $proc, $peb, $teb (name without the '$'). */
typedef int (*fj_pseudo_reg_fn)(fj_ctx *ctx, const char *name, uint64_t *value);

struct fj_ctx {
    fj_target target;
    FILE *out;   /* command output (default stdout) */
    FILE *log;   /* optional tee, see .logopen */
    int quit;    /* set by the 'q' command */
    int quiet;   /* >0 suppresses fj_out (used while resolving symbols inside expressions) */

    fj_mem mem;  /* physical memory source (live target by default; tests swap it) */
    /* Physical page cache for the live target: the guest is frozen while we look, so a page read once is
     * valid until the target's epoch changes (resume/stop). Allocated on first use. */
    struct fj_pcache_entry *pcache;
    uint32_t pcache_epoch;
    /* Loaded-module snapshot, valid for one epoch (see winmodel.c). */
    fj_module_snapshot *mods;
    size_t nmods;
    uint32_t mods_epoch;
    int mods_valid;
    uint64_t dtb;      /* address-space override for virtual reads */
    int dtb_set;       /* 0 = use the CPU's current CR3 */
    uint64_t cr3_cache;
    uint32_t cr3_epoch;
    int cr3_valid;
    fj_paging pg_mode;     /* paging format of the stopped CPU (cached per epoch) */
    int pg_pse;
    uint32_t pg_epoch;
    int pg_valid;
    uint64_t dump_next; /* where a bare 'db' continues */
    uint64_t dis_next;  /* where a bare 'u' continues */

    fj_bp bps[FJ_MAX_BPS];
    int next_bp_id;
    fj_symcfg symcfg;     /* symbol path: where PDBs come from */
    fj_symmod symmods[FJ_MAX_SYMMODS];
    int nsymmods;
    fj_objmodel objmodel; /* loaded lazily from the kernel PDB by the object commands */
    fj_winmodel winmodel; /* structure offsets; bootstrap table, replaced from the PDB in M4 */
    fj_kernel kernel;  /* filled by fj_kernel_find / !kernel */

    fj_pseudo_reg_fn pseudo_reg;
    fj_sym_lookup_fn sym_lookup; /* set by the symbol layer; NULL = numbers/registers only */
};

int fj_ctx_init(fj_ctx *ctx);
void fj_ctx_free(fj_ctx *ctx);
/* printf to ctx->out and, if open, ctx->log */
int fj_out(fj_ctx *ctx, const char *fmt, ...) __attribute__((format(printf, 2, 3)));

#endif
