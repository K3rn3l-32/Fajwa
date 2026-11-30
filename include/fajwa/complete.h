#ifndef FAJWA_COMPLETE_H
#define FAJWA_COMPLETE_H

#include "fajwa/types.h"

#define FJ_COMPLETE_MAX 400

/* Tab-completion candidates for the word `text` that starts at offset `start` of `line`.
 *  - first word: command names
 *  - "@" / "$" prefix: registers and pseudo-registers
 *  - "module!prefix": symbols of that module (only if its PDB is already loaded: completion never downloads)
 *  - otherwise: registers, loaded module names, and kernel symbols
 *  - arguments of commands that take file names return 0 matches with *wants_files = 1 so the caller can fall back
 *    to filename completion.
 * Fills out[] with malloc'd strings (caller frees); returns the count. */
size_t fj_complete(fj_ctx *c, const char *line, size_t start, const char *text, char **out, size_t max, int *wants_files);

#endif
