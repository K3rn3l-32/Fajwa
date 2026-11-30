#ifndef FAJWA_WINMODEL_H
#define FAJWA_WINMODEL_H

#include "fajwa/types.h"
#include "fajwa/winoffsets.h"

#define FJ_MAX_PROCESSES 8192
#define FJ_MAX_THREADS 65536
#define FJ_MAX_MODULES 4096

/* Doubly-linked-list walk with entry cap, cycle detection and Flink/Blink consistency checks.
 * cb gets the address of each LIST_ENTRY (not the containing struct); non-zero return stops early.
 * Returns FJ_OK, FJ_ELIMIT (cap or cycle), FJ_EPROTO (broken links / non-kernel pointers) or a read error. */
typedef int (*fj_list_cb)(void *user, uint64_t entry);
int fj_list_walk(fj_ctx *c, uint64_t head, size_t max_entries, fj_list_cb cb, void *user);

/* UNICODE_STRING at addr -> UTF-8 (BMP only; others become '?'). Truncates to cap-1. */
int fj_read_unicode_string(fj_ctx *c, uint64_t addr, char *out, size_t cap);

typedef struct fj_proc {
    uint64_t eprocess, pid, ppid, dtb, peb, objtable, createtime;
    uint32_t active_threads;
    char name[16];
} fj_proc;

typedef struct fj_thread {
    uint64_t ethread, pid, tid, start, win32start, teb;
    uint8_t state, priority;
} fj_thread;

typedef struct fj_module {
    uint64_t entry, base;
    uint32_t size;
    char name[64];
    char path[260];
} fj_module;

/* Make sure the kernel is located and the model is usable. On failure prints why. */
int fj_win_ready(fj_ctx *c);
/* Architecture-stable defaults that exist before any symbols are loaded: only the LDR_DATA_TABLE_ENTRY
 * fields (unchanged from x64 XP to Windows 11). Everything else is filled from the PDB (fj_winmodel_from_pdb). */
void fj_winmodel_defaults(fj_winmodel *m);

int fj_proc_read(fj_ctx *c, uint64_t eprocess, fj_proc *p);
typedef int (*fj_proc_cb)(void *user, const fj_proc *p);
int fj_proc_enum(fj_ctx *c, fj_proc_cb cb, void *user);
int fj_proc_find(fj_ctx *c, uint64_t pid, fj_proc *out);
int fj_proc_by_dtb(fj_ctx *c, uint64_t cr3, fj_proc *out);

int fj_thread_read(fj_ctx *c, uint64_t ethread, fj_thread *t);
typedef int (*fj_thread_cb)(void *user, const fj_thread *t);
int fj_thread_enum(fj_ctx *c, uint64_t eprocess, fj_thread_cb cb, void *user);
int fj_current_thread(fj_ctx *c, uint64_t *ethread);

int fj_module_read(fj_ctx *c, uint64_t entry, fj_module *m);
typedef int (*fj_module_cb)(void *user, const fj_module *m);
int fj_module_enum(fj_ctx *c, fj_module_cb cb, void *user);
/* Name (case-insensitive, extension optional) or address -> module. */
int fj_module_find(fj_ctx *c, const char *name, fj_module *out);
int fj_module_for_addr(fj_ctx *c, uint64_t addr, fj_module *out);

/* Default expression symbol hook: module names ("nt", "hal") -> image base. */
int fj_sym_lookup_default(fj_ctx *c, const char *name, uint64_t *addr);

/* $pid $tid $thread $proc $peb $teb for the thread running on the CPU. FJ_ENOTFOUND for other names. */
int fj_pseudo_reg_default(fj_ctx *c, const char *name, uint64_t *value);

#endif
