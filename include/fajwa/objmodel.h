#ifndef FAJWA_OBJMODEL_H
#define FAJWA_OBJMODEL_H

#include <stdint.h>

typedef struct fj_bitf { uint32_t off; uint8_t pos, len; } fj_bitf;

/* Kernel object-manager / pool / I/O structure offsets, all read from the kernel PDB (nothing hardcoded). */
typedef struct fj_objmodel {
    int valid;
    /* _POOL_HEADER */
    uint32_t pool_unit;           /* sizeof(_POOL_HEADER): the allocation granule */
    fj_bitf ph_prev, ph_block, ph_type;
    uint32_t ph_tag;
    /* _OBJECT_HEADER and friends */
    uint32_t oh_pointercount, oh_handlecount, oh_typeindex, oh_infomask, oh_flags, oh_body;
    uint32_t ot_name;             /* _OBJECT_TYPE.Name */
    uint32_t ni_name, ni_dir;     /* _OBJECT_HEADER_NAME_INFO */
    uint32_t od_buckets, ode_chain, ode_object;
    /* handles */
    uint32_t ht_tablecode, ht_next;
    uint32_t hte_size, hte_access;    /* Windows 7: GrantedAccess is a plain dword at hte_access */
    int hte_packed;                   /* Windows 10/11: the entry is bitfields (below) instead */
    fj_bitf hte_ptr, hte_bits;        /* _HANDLE_TABLE_ENTRY.ObjectPointerBits (44 bits at 20) / GrantedAccessBits (25 bits) */
    /* segment-heap variable-size (VS) chunks (Windows 10 2004+ / Windows 11 kernel pool); vs_ok = all of this was found in the PDB */
    int vs_ok;
    uint32_t vs_hdr;              /* sizeof(_HEAP_VS_CHUNK_HEADER): bytes between a chunk's start and its pool header */
    uint32_t vs_bit_us, vs_bit_prev, vs_bit_alloc;   /* absolute bit positions inside the 64-bit Sizes word */
    uint32_t vs_len_us, vs_len_prev, vs_len_alloc;
    uint32_t hg_heapkey;          /* _RTLP_HP_HEAP_GLOBALS.HeapKey */
    /* drivers / devices / irps */
    uint32_t dr_start, dr_size, dr_name, dr_init, dr_unload, dr_major, dr_dev;
    uint32_t dv_refcount, dv_driver, dv_next, dv_attached, dv_curirp, dv_flags, dv_chars, dv_ext, dv_type, dv_stack;
    uint32_t ir_size, ir_mdl, ir_flags, ir_sysbuf, ir_status, ir_info, ir_reqmode, ir_pending, ir_stackcount, ir_curloc, ir_cancel, ir_userbuf,
        ir_thread, ir_cursl;
    uint32_t sl_size, sl_major, sl_minor, sl_flags, sl_control, sl_device, sl_completion, sl_context;
} fj_objmodel;

#endif
