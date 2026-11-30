#ifndef FAJWA_KERNEL_H
#define FAJWA_KERNEL_H

#include "fajwa/pe.h"

#include <stdint.h>

typedef struct fj_ctx fj_ctx;

typedef struct fj_kernel {
    int found;
    char method[40];             /* how the base was located */
    uint64_t base;
    uint32_t size;
    fj_pe pe;
    int have_pdb;
    fj_pdb_id pdb;
    uint32_t build_raw;          /* NtBuildNumber (high nibble 0xF = free, 0xC = checked) */
    uint32_t build;
    int have_build;
    uint16_t major, minor;       /* from KdVersionBlock if available, else PE OS version */
    uint64_t kpcr;
    uint64_t kd_version_block;   /* 0 if not used / not valid */
    uint64_t ps_loaded_module_list;
    uint64_t kdbg;                 /* KDDEBUGGER_DATA64 (found by scanning ntoskrnl's data for 'KDBG') */
    uint64_t ps_active_process_head;
    uint64_t ps_initial_system_process; /* address of the pointer variable (export) */
} fj_kernel;

/* Locate ntoskrnl in the (halted) guest and fill ctx->kernel. On failure returns an error and
 * *why (static string) explains in plain words. */
int fj_kernel_find(fj_ctx *c, const char **why);

/* Image-relative reader over guest virtual memory, for the PE parser. */
int fj_kernel_pe_io(fj_ctx *c, uint64_t base, fj_pe_io *io, void **state);

/* "Windows 7 SP1 / Server 2008 R2 SP1" style guess; never NULL. */
const char *fj_windows_name(uint16_t major, uint16_t minor, uint32_t build);

/* Wire layout constants (x64 Windows, stable across Win7..Win11 unless noted). */
#define FJ_KPCR_SELF 0x18
#define FJ_KPCR_IDTBASE 0x38
#define FJ_KPCR_KDVERSIONBLOCK 0x108
#define FJ_LDR_DLLBASE 0x30
#define FJ_LDR_SIZEOFIMAGE 0x40
#define FJ_LDR_FULLDLLNAME 0x48
#define FJ_LDR_BASEDLLNAME 0x58

#endif
