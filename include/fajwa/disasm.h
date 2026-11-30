#ifndef FAJWA_DISASM_H
#define FAJWA_DISASM_H

#include "fajwa/types.h"

typedef struct fj_insn {
    uint64_t addr;
    uint8_t size;
    uint8_t bytes[16];
    char mnem[32];
    char ops[160];
    int is_call, is_jump, is_ret, is_valid;
    int has_target;       /* direct branch/call with an immediate destination */
    uint64_t target;
} fj_insn;

/* Disassemble one instruction at a guest virtual address, in the CPU's current mode (16/32/64-bit).
 * Unreadable or undecodable bytes give is_valid=0, size=1, mnem "(bad)" -- never garbage. */
int fj_disasm_one(fj_ctx *c, uint64_t addr, fj_insn *out);

typedef int (*fj_insn_cb)(void *user, const fj_insn *insn);
int fj_disasm_range(fj_ctx *c, uint64_t addr, size_t count, fj_insn_cb cb, void *user);

#endif
