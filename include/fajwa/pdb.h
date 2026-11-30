#ifndef FAJWA_PDB_H
#define FAJWA_PDB_H

#include "fajwa/pe.h"

#include <stddef.h>
#include <stdint.h>

/* PDB (MSF 7.00) reader: PDB info stream, DBI, public symbols and TPI type records.
 * Everything is bounds-checked: the file is untrusted input. */
typedef struct fj_pdb fj_pdb;

#define FJ_PDB_MAX_FILE (1024ull << 20)
#define FJ_PDB_MAX_TYPES (8u << 20)

int fj_pdb_open_file(const char *path, const fj_pdb_id *expect, fj_pdb **out, const char **why);
/* The buffer is copied. */
int fj_pdb_open_mem(const uint8_t *data, size_t len, const fj_pdb_id *expect, fj_pdb **out, const char **why);
void fj_pdb_close(fj_pdb *p);
int fj_pdb_identity(const fj_pdb *p, uint8_t guid[16], uint32_t *age, uint32_t *timestamp);

/* ---- public symbols ---- */
size_t fj_pdb_nsyms(const fj_pdb *p);
/* Exact (case-sensitive) match preferred, then case-insensitive. */
int fj_pdb_sym_by_name(const fj_pdb *p, const char *name, uint32_t *rva);
/* Greatest symbol with rva <= the given one. */
int fj_pdb_sym_by_addr(const fj_pdb *p, uint32_t rva, const char **name, uint32_t *sym_rva);
/* First symbol with rva strictly greater than the given one (for "ln"). */
int fj_pdb_sym_next(const fj_pdb *p, uint32_t rva, const char **name, uint32_t *next_rva);
/* i-th symbol in address order. */
int fj_pdb_sym_at(const fj_pdb *p, size_t i, const char **name, uint32_t *rva);

/* ---- types ---- */
enum { FJ_TK_NONE = 0, FJ_TK_STRUCT, FJ_TK_UNION, FJ_TK_ENUM, FJ_TK_POINTER, FJ_TK_ARRAY, FJ_TK_BASE,
       FJ_TK_BITFIELD, FJ_TK_PROC, FJ_TK_VOID };

typedef struct fj_tinfo {
    int kind;
    uint32_t ti;        /* after forward-reference resolution */
    uint64_t size;      /* bytes (0 = unknown / void / function) */
    const char *name;   /* struct/union/enum/base name; "" if anonymous */
    uint32_t target;    /* pointer/array element, bitfield/enum underlying */
    uint32_t nmembers;
    uint8_t is_const, is_volatile;
    uint8_t ptr_size, ptr_ref;   /* ptr_ref: 1 = lvalue ref, 2 = rvalue ref */
    uint8_t bit_len, bit_pos;
    int is_signed;      /* base integer types */
    int is_char;        /* 1-byte character-like (dt prints strings) */
    int is_float;
} fj_tinfo;

int fj_pdb_type(const fj_pdb *p, uint32_t ti, fj_tinfo *out);
/* Complete (non-forward-reference) struct/union/enum by name; case-insensitive fallback. */
int fj_pdb_find_type(const fj_pdb *p, const char *name, uint32_t *ti);
/* Printable type name: "_LIST_ENTRY", "Ptr64 Void", "[15] UChar". */
int fj_pdb_type_name(const fj_pdb *p, uint32_t ti, char *buf, size_t cap);

/* Data members of a struct/union in declaration order (follows fieldlist continuations; skips static
 * members, methods, nested types, vfptrs). Base classes appear as members with an empty name. */
typedef int (*fj_member_cb)(void *user, const char *name, uint32_t type, uint64_t offset);
int fj_pdb_members(const fj_pdb *p, uint32_t ti, fj_member_cb cb, void *user);
typedef int (*fj_enum_cb)(void *user, const char *name, int64_t value);
int fj_pdb_enumerators(const fj_pdb *p, uint32_t ti, fj_enum_cb cb, void *user);

/* Offset of a (possibly dotted) member path inside a struct, looking through anonymous unions/structs:
 * ("_EPROCESS", "Pcb.DirectoryTableBase"). *type_ti is the member's type. */
int fj_pdb_member_path(const fj_pdb *p, const char *type_name, const char *path, uint32_t *offset, uint32_t *type_ti);
uint32_t fj_pdb_type_count(const fj_pdb *p);

#endif
