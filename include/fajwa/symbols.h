#ifndef FAJWA_SYMBOLS_H
#define FAJWA_SYMBOLS_H

#include "fajwa/pdb.h"
#include "fajwa/types.h"
#include "fajwa/winmodel.h"

/* Short display name of a module: "ntoskrnl.exe" -> "nt", "NDIS.SYS" -> "ndis". */
void fj_sym_short_name(const char *module_name, char *out, size_t cap);

/* Find (or create) the slot for a module, by short name or by base address. */
fj_symmod *fj_sym_slot(fj_ctx *c, const char *short_name);

/* Load the PDB for a module (download if needed). Prints progress unless the context is quiet.
 * Returns FJ_OK if symbols are available afterwards. A failed attempt is remembered (see .reload). */
int fj_sym_load_kernel(fj_ctx *c);
int fj_sym_load_module(fj_ctx *c, const char *short_name, fj_symmod **out);

/* The kernel's PDB if already loaded (never triggers a download). */
const fj_pdb *fj_sym_kernel_pdb(fj_ctx *c);

/* "mod!symbol" or bare "symbol" -> address. Loads symbols for the named module on demand. */
int fj_sym_resolve(fj_ctx *c, const char *name, uint64_t *addr);
int fj_sym_lookup_hook(fj_ctx *c, const char *name, uint64_t *addr);

/* "nt!NtOpenProcess+0x12" for an address. autoload: 0 = only symbols already loaded, 1 = load (may download),
 * 2 = also load the kernel's symbols if they are in the local cache (no network). */
int fj_sym_describe(fj_ctx *c, uint64_t addr, int autoload, char *out, size_t cap, uint64_t *disp);

void fj_sym_unload_all(fj_ctx *c);
void fj_sym_forget(fj_ctx *c, const char *short_name); /* NULL = everything */

/* Replace the structure offsets with the PDB's. On failure *missing names the first field not found. */
int fj_winmodel_from_pdb(fj_winmodel *m, const fj_pdb *pdb, const char **missing);

#endif
