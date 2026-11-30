#ifndef FAJWA_MEM_H
#define FAJWA_MEM_H

#include "fajwa/types.h"

/* Point ctx->mem at the live target's physical memory. */
int fj_mem_attach_target(fj_ctx *c);

/* Drop cached physical pages (done automatically when the target resumes). */
void fj_mem_free_cache(fj_ctx *c);
void fj_mem_flush_cache(fj_ctx *c);

int fj_read_phys(fj_ctx *c, uint64_t pa, void *buf, size_t len);
/* Address space used for virtual reads: ctx->dtb if set, else the CPU's current CR3. */
int fj_cur_cr3(fj_ctx *c, uint64_t *cr3);
/* Paging format the CPU is in right now: 4-level long mode, PAE, legacy 32-bit, or none (linear == physical).
 * Without CR0/CR4/EFER (a stub that does not expose them) long mode is assumed. FJ_EUNSUPPORTED for 5-level paging. */
int fj_cur_paging(fj_ctx *c, fj_paging *mode, int *pse);
/* Walk with the current paging format. */
int fj_vtop_cr3(fj_ctx *c, uint64_t cr3, uint64_t va, fj_walk *w);
int fj_read_virt(fj_ctx *c, uint64_t va, void *buf, size_t len, size_t *got);
int fj_read_virt_cr3(fj_ctx *c, uint64_t cr3, uint64_t va, void *buf, size_t len, size_t *got);
int fj_vtop(fj_ctx *c, uint64_t va, fj_walk *w);

int fj_read_u8(fj_ctx *c, uint64_t va, uint8_t *out);
int fj_read_u16(fj_ctx *c, uint64_t va, uint16_t *out);
int fj_read_u32(fj_ctx *c, uint64_t va, uint32_t *out);
int fj_read_u64(fj_ctx *c, uint64_t va, uint64_t *out);

/* Expression evaluator: numbers (hex default, 0n decimal, ` separators), registers,
 * symbols (via ctx->sym_lookup), + - * / % & | ^ << >> ~ ( ), poi() qwo() dwo() wo() by().
 * On success *end (optional) points after the expression. Prints its own syntax errors. */
int fj_eval(fj_ctx *c, const char *expr, uint64_t *out, const char **end);

#endif
