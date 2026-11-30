#ifndef FAJWA_SYMFETCH_H
#define FAJWA_SYMFETCH_H

#include "fajwa/pe.h"

#include <stddef.h>

/* Symbol path / cache / download. The path uses _NT_SYMBOL_PATH syntax:
 *   srv*<cache>*<url>[*<url>...]   symsrv*symsrv.dll*<cache>*<url>   cache*<dir>   <plain directory>
 * several entries separated by ';'. Layout on disk is the symbol-store layout:
 *   <root>/<name>.pdb/<GUID><age>/<name>.pdb                                            */
#define FJ_SYM_MAX_ENTRIES 8
#define FJ_SYM_MAX_URLS 4

typedef struct fj_symentry {
    int is_server;
    char dir[512];                    /* local store, or the cache for a server entry ("" = default cache) */
    char url[FJ_SYM_MAX_URLS][256];
    int nurls;
} fj_symentry;

typedef struct fj_symcfg {
    fj_symentry e[FJ_SYM_MAX_ENTRIES];
    int n;
    int offline;          /* never touch the network */
    int check_magic;      /* require the MSF signature on downloaded files (tests turn it off) */
    char default_cache[512];
} fj_symcfg;

int fj_symcfg_parse(fj_symcfg *c, const char *spec);
/* $FAJWA_SYMBOL_PATH, else $_NT_SYMBOL_PATH, else srv*~/.fajwa/symbols*https://msdl.microsoft.com/download/symbols.
 * $FAJWA_OFFLINE=1 sets offline. */
int fj_symcfg_default(fj_symcfg *c);
int fj_symcfg_describe(const fj_symcfg *c, char *out, size_t cap);

/* A PDB name from guest memory is untrusted: letters, digits, . _ - only, no leading '.', <= 100 chars. */
int fj_sym_valid_name(const char *name);
/* "<root>/<name>/<GUIDAGE>/<name>" */
int fj_sym_store_path(const char *root, const fj_pdb_id *id, char *out, size_t cap);
/* Existing file in any local store / cache. FJ_ENOTFOUND if none. */
int fj_sym_find_local(const fj_symcfg *c, const fj_pdb_id *id, char *out, size_t cap);
/* Local lookup first, then download (HTTP(S)/file, plain then compressed .pd_/CAB) into the cache.
 * `log` (optional) receives a short human-readable trail of what was tried. */
int fj_sym_fetch(const fj_symcfg *c, const fj_pdb_id *id, char *out, size_t cap, const char **why, char *log, size_t logcap);

#endif
