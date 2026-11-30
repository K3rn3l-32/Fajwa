#ifndef FAJWA_BP_H
#define FAJWA_BP_H

#include "fajwa/types.h"

/* ---- table ---- */
int fj_bp_add(fj_ctx *c, int type, uint64_t addr, unsigned len, const char *expr, const char *cond, int *id);
/* id < 0 means all. FJ_ENOTFOUND if a specific id does not exist. */
int fj_bp_clear(fj_ctx *c, int id);
int fj_bp_enable(fj_ctx *c, int id, int on);
const fj_bp *fj_bp_get(const fj_ctx *c, int id);

/* ---- run control ---- */
typedef struct fj_runres {
    fj_stop stop;
    int bp_id;            /* user breakpoint that caused the stop, or -1 */
    int interrupted;      /* stopped by Ctrl-C */
    int stepped;          /* a plain single-step completed */
    int reached_temp;     /* an internal temporary breakpoint (p / gu / g <addr>) was reached */
    int gone;             /* the target exited / was killed */
} fj_runres;

/* Continue until a breakpoint (whose condition holds), an interrupt, or a stop. */
int fj_run_go(fj_ctx *c, fj_runres *r);
/* Continue until `addr` is reached (plus any user breakpoint). */
int fj_run_go_to(fj_ctx *c, uint64_t addr, fj_runres *r);
/* One instruction. */
int fj_run_step(fj_ctx *c, fj_runres *r);
/* One instruction, stepping over calls and rep-prefixed string instructions. */
int fj_run_step_over(fj_ctx *c, fj_runres *r);
/* Run until the current function returns (calls are stepped over). */
int fj_run_go_up(fj_ctx *c, fj_runres *r);

/* "Breakpoint 0 hit" + "nt!Sym+0x4:" + the current instruction. */
int fj_report_stop(fj_ctx *c, const fj_runres *r);
/* Only the "nt!Sym+0x4:" label and the current instruction. */
int fj_show_location(fj_ctx *c);

/* Condition text -> true/false. "process == name" compares the current process image; anything else is an
 * expression that must be non-zero. Errors are reported and count as true (so a bad condition still breaks). */
int fj_bp_cond_true(fj_ctx *c, const char *cond, int *result);

/* Remove every breakpoint from the guest (they are only planted while it runs). */
int fj_bp_unplant_all(fj_ctx *c);

#endif
