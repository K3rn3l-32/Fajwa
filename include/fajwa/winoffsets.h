#ifndef FAJWA_WINOFFSETS_H
#define FAJWA_WINOFFSETS_H

#include <stdint.h>

/* Offsets of the kernel structures we read. M3 bootstraps these for Windows 7 SP1 x64 only;
 * once a PDB is loaded (M4) every field is replaced from the type information. */
typedef struct fj_winmodel {
    int valid;
    int from_pdb;
    /* KPCR / KPRCB */
    uint32_t kpcr_current_thread;   /* KPCR + this -> KTHREAD*  (Prcb.CurrentThread) */
    /* EPROCESS */
    uint32_t ep_dtb, ep_threadhead_kproc, ep_pid, ep_links, ep_ppid, ep_name, ep_peb, ep_activethreads,
        ep_objtable, ep_createtime;
    /* ETHREAD */
    uint32_t et_cid_pid, et_cid_tid, et_threadlist, et_start, et_win32start, et_teb, et_state, et_priority;
    uint32_t ep_threadhead;         /* EPROCESS.ThreadListHead (links ETHREAD.ThreadListEntry) */
    /* LDR_DATA_TABLE_ENTRY */
    uint32_t ldr_dllbase, ldr_entry, ldr_size, ldr_fullname, ldr_basename;
} fj_winmodel;

#endif
