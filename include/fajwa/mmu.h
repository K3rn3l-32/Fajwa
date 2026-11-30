#ifndef FAJWA_MMU_H
#define FAJWA_MMU_H

#include <stddef.h>
#include <stdint.h>

/* Physical memory source. The page walker only needs this, so it can be
 * tested against fake memory and plugged into a live target. */
typedef struct fj_mem {
    /* Read exactly len bytes at physical address pa. FJ_OK, or FJ_EFAULT if unreadable. */
    int (*read_phys)(void *user, uint64_t pa, void *buf, size_t len);
    void *user;
} fj_mem;

/* x86-64 page-table entry bits */
#define FJ_PTE_P   (1ULL << 0)
#define FJ_PTE_RW  (1ULL << 1)
#define FJ_PTE_US  (1ULL << 2)
#define FJ_PTE_PWT (1ULL << 3)
#define FJ_PTE_PCD (1ULL << 4)
#define FJ_PTE_A   (1ULL << 5)
#define FJ_PTE_D   (1ULL << 6)
#define FJ_PTE_PS  (1ULL << 7)
#define FJ_PTE_G   (1ULL << 8)
#define FJ_PTE_NX  (1ULL << 63)
#define FJ_PTE_ADDR_MASK 0x000ffffffffff000ULL

/* Which page-table format the CPU is using (from CR0.PG, CR4.PAE/PSE, EFER.LMA). */
typedef enum {
    FJ_PAGING_NONE = 0,   /* paging off: linear == physical (real mode, or flat protected mode) */
    FJ_PAGING_LEGACY32,   /* 2-level, 4-byte entries, 4 KiB pages (and 4 MiB with CR4.PSE) */
    FJ_PAGING_PAE,        /* 3-level, 8-byte entries, 4 KiB / 2 MiB pages, NX */
    FJ_PAGING_LONG4       /* 4-level x86-64 */
} fj_paging;

typedef struct fj_walk_step {
    int level;         /* 4=PML4E 3=PDPTE 2=PDE 1=PTE */
    uint64_t index;
    uint64_t entry_pa; /* where the entry lives */
    uint64_t entry;
} fj_walk_step;

typedef struct fj_walk {
    uint64_t va;
    uint64_t cr3;
    fj_walk_step step[4];
    int nsteps;
    int fault_level;     /* level whose entry was not present (0 = none) */
    uint64_t pa;         /* translated address (valid when the walk succeeded) */
    uint64_t page_size;  /* 4096, 2 MiB or 1 GiB */
    int writable;        /* effective RW (all levels) */
    int user;            /* effective US (all levels) */
    int nx;              /* effective NX (any level) */
    fj_paging mode;
} fj_walk;

/* Returns FJ_OK, FJ_ENONCANON, FJ_EPAGE (w->fault_level/nsteps say where) or FJ_EFAULT. */
int fj_mmu_walk(const fj_mem *m, uint64_t cr3, uint64_t va, fj_walk *w);   /* 4-level long mode */
/* Any paging format. pse: CR4.PSE (4 MiB pages in LEGACY32; PSE-36 high bits are honored). Returns FJ_OK,
 * FJ_ENONCANON (non-canonical / over 32 bits), FJ_EPAGE (w->fault_level/nsteps say where) or FJ_EFAULT. */
int fj_mmu_walk_mode(const fj_mem *m, fj_paging mode, int pse, uint64_t cr3, uint64_t va, fj_walk *w);
int fj_mmu_read_virt_mode(const fj_mem *m, fj_paging mode, int pse, uint64_t cr3, uint64_t va, void *buf, size_t len, size_t *got);
/* Read virtual memory through cr3. Reads as much as possible; *got = bytes read.
 * Returns FJ_OK only if all len bytes were read, else the error of the first failing page. */
int fj_mmu_read_virt(const fj_mem *m, uint64_t cr3, uint64_t va, void *buf, size_t len, size_t *got);
/* "P RW US A D PS G NX" style description of entry flag bits. */
int fj_pte_flags_str(uint64_t entry, char *out, size_t cap);

#endif
