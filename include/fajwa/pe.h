#ifndef FAJWA_PE_H
#define FAJWA_PE_H

#include <stddef.h>
#include <stdint.h>

/* Bounds-checked parser for PE images laid out the way the loader maps them
 * (RVA == offset). The image is reached through a reader callback, so the same
 * code works on guest memory and on fake memory in tests. */
typedef struct fj_pe_io {
    /* Read len bytes at image-relative address rva. */
    int (*read)(void *user, uint64_t rva, void *buf, size_t len);
    void *user;
} fj_pe_io;

#define FJ_PE_MAX_SECTIONS 96
#define FJ_PE_MAX_IMAGE (512u << 20)
#define FJ_PE_DIR_EXPORT 0
#define FJ_PE_DIR_EXCEPTION 3
#define FJ_PE_DIR_DEBUG 6

typedef struct fj_pe_section {
    char name[9];
    uint32_t vaddr;
    uint32_t vsize;
    uint32_t raw_size;
    uint32_t characteristics;
} fj_pe_section;

typedef struct fj_pe {
    int is64;
    uint16_t machine;
    uint32_t timestamp;
    uint32_t size_of_image;
    uint32_t size_of_headers;
    uint32_t entry_rva;
    uint32_t checksum;
    uint64_t image_base;
    uint16_t os_major, os_minor;
    uint16_t nsections;
    fj_pe_section sec[FJ_PE_MAX_SECTIONS];
    uint32_t dir_rva[16];
    uint32_t dir_size[16];
} fj_pe;

typedef struct fj_pdb_id {
    uint8_t guid[16];   /* as stored: Data1/2/3 little-endian, Data4 bytes */
    uint32_t age;
    char name[260];     /* e.g. "ntkrnlmp.pdb" (path stripped) */
} fj_pdb_id;

/* Validates and parses the headers. FJ_EPROTO if it is not a well-formed PE. */
int fj_pe_parse(const fj_pe_io *io, fj_pe *pe);
/* CodeView (RSDS) PDB reference from the debug directory. FJ_ENOTFOUND if absent. */
int fj_pe_pdb_id(const fj_pe_io *io, const fj_pe *pe, fj_pdb_id *id);
/* Look up an export by name (binary search; export names are sorted per the PE spec).
 * *forwarder is set if the export is a forwarder string rather than code/data. */
int fj_pe_export(const fj_pe_io *io, const fj_pe *pe, const char *name, uint32_t *rva, int *forwarder);
/* Visit every named export; return non-zero from cb to stop. */
typedef int (*fj_pe_export_cb)(void *user, const char *name, uint32_t rva, int forwarder);
int fj_pe_export_enum(const fj_pe_io *io, const fj_pe *pe, fj_pe_export_cb cb, void *user);
/* Which section contains rva? NULL if none (headers or outside). */
const fj_pe_section *fj_pe_section_for_rva(const fj_pe *pe, uint32_t rva);

/* Symbol-server key: "<name>/<GUID uppercase hex><age hex>/<name>" */
int fj_pdb_key(const fj_pdb_id *id, char *out, size_t cap);
/* "{XXXXXXXX-XXXX-XXXX-XXXX-XXXXXXXXXXXX}" */
int fj_pdb_guid_str(const fj_pdb_id *id, char *out, size_t cap);

#endif
