#ifndef FAJWA_UNWIND_H
#define FAJWA_UNWIND_H

#include "fajwa/types.h"

/* x64 register numbering used by unwind codes */
enum { FJ_R_RAX, FJ_R_RCX, FJ_R_RDX, FJ_R_RBX, FJ_R_RSP, FJ_R_RBP, FJ_R_RSI, FJ_R_RDI, FJ_R_R8, FJ_R_R9, FJ_R_R10, FJ_R_R11,
       FJ_R_R12, FJ_R_R13, FJ_R_R14, FJ_R_R15 };

enum { FJ_UW_PDATA = 0, FJ_UW_LEAF, FJ_UW_FRAMEPTR, FJ_UW_EPILOGUE, FJ_UW_MACHFRAME, FJ_UW_NONE };

typedef struct fj_frame {
    uint64_t rip;      /* where this frame is executing / will resume */
    uint64_t sp;       /* stack pointer in this frame ("Child-SP") */
    uint64_t ret;      /* return address into the caller (0 if the walk ends here) */
    int how;           /* how the next frame was derived (FJ_UW_*) */
} fj_frame;

/* Walk up to max frames starting at (rip, regs[]); regs[FJ_R_RSP] is the stack pointer. Reads guest memory through the
 * current address space. *stop_reason (static string) says why the walk ended. Never trusts the stack: every step must
 * move the stack pointer upward, stay in kernel space, and keep reading valid memory. */
int fj_unwind_stack(fj_ctx *c, uint64_t rip, const uint64_t regs[16], int max, fj_frame *out, int *nout, const char **stop_reason);

#endif
