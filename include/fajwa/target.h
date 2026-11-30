#ifndef FAJWA_TARGET_H
#define FAJWA_TARGET_H

#include "fajwa/rsp.h"

#include <stddef.h>
#include <stdint.h>

#define FJ_MAX_REGS 512
#define FJ_MAX_G 16384
#define FJ_REG_NAME 24
#define FJ_XML_MAX (256u * 1024u)

typedef struct fj_reg_desc {
    char name[FJ_REG_NAME];
    uint16_t bits;     /* multiple of 8 */
    uint16_t regnum;
    uint32_t off;      /* byte offset inside the 'g' reply */
} fj_reg_desc;

typedef enum { FJ_MODE_UNKNOWN = 0, FJ_MODE_REAL16, FJ_MODE_PROT32, FJ_MODE_LONG64 } fj_cpu_mode;
typedef enum { FJ_STOP_NONE = 0, FJ_STOP_SIGNAL, FJ_STOP_EXITED, FJ_STOP_KILLED } fj_stop_kind;

typedef struct fj_stop {
    int kind;
    int signal;       /* SIGTRAP=5, SIGINT=2, ... for FJ_STOP_SIGNAL/KILLED */
    int exit_code;
    uint64_t thread;
    int has_thread;
    int core;
    int has_core;
    int has_pc;
    uint64_t pc;      /* from the T packet, if the stub included it */
    char reason[16];  /* "swbreak", "hwbreak", "watch", "rwatch", "awatch", or "" */
    int has_watch;
    uint64_t watch_addr; /* data address of a watchpoint hit */
} fj_stop;

typedef struct fj_target {
    fj_rsp rsp;
    uint8_t *rbuf;       /* reply buffer */
    size_t rcap;
    size_t packet_size;  /* negotiated PacketSize (clamped) */
    int has_xml, has_swbreak, has_hwbreak, has_noack;
    char arch[32];       /* e.g. "i386:x86-64" */
    int arch_bits;       /* 32 / 64 / 0 unknown */
    int regs_fallback;   /* 1 = hardcoded layout, no target.xml */
    fj_reg_desc regs[FJ_MAX_REGS];
    size_t nregs;
    uint32_t reg_bytes;  /* sum of register sizes */
    uint8_t g[FJ_MAX_G];
    size_t glen;
    int g_valid;
    int running;
    int detach_on_close; /* send 'c' on close so QEMU resumes the guest (a bare socket close leaves it paused) */
    int phys_mode;       /* Qqemu.PhyMemMode is on: 'm' reads physical memory */
    int has_phys_mode;   /* stub supports Qqemu.PhyMemMode */
    uint32_t step_retries; /* steps re-issued because QEMU reported a trap without executing anything */
    uint32_t epoch;      /* bumped on every resume/stop: invalidates cached register-derived state */
    int last_err;        /* last Exx code from the target */
    fj_stop last_stop;
} fj_target;

/* ---- pure parsers (unit-tested without a socket) ---- */
int fj_stop_parse(const fj_target *t, const char *pkt, size_t len, fj_stop *out);

/* ---- lifecycle ---- */
int fj_target_init(fj_target *t);
int fj_target_open(fj_target *t, const char *host, const char *port, int timeout_ms);
int fj_target_attach_fd(fj_target *t, int fd, int timeout_ms); /* tests */
int fj_target_handshake(fj_target *t);
int fj_target_reconnect(fj_target *t);
void fj_target_close(fj_target *t);

/* ---- state ---- */
int fj_target_halt_reason(fj_target *t, fj_stop *out);   /* '?' */
int fj_target_read_regs(fj_target *t);                   /* 'g' */
int fj_target_reg_find(const fj_target *t, const char *name, const fj_reg_desc **out);
int fj_target_reg_u64(fj_target *t, const char *name, uint64_t *out);
int fj_target_pc(fj_target *t, uint64_t *out);
int fj_target_mode(fj_target *t, fj_cpu_mode *out);

/* ---- memory (raw 'm' packets; address space depends on phys_mode) ---- */
int fj_target_set_phys_mode(fj_target *t, int on);
/* Read exactly len bytes (chunked). FJ_EFAULT if the stub returns an error. */
int fj_target_read_mem(fj_target *t, uint64_t addr, void *buf, size_t len);

/* ---- breakpoints / watchpoints ('Z'/'z' packets) ---- */
enum { FJ_BP_SW = 0, FJ_BP_HW = 1, FJ_WP_WRITE = 2, FJ_WP_READ = 3, FJ_WP_ACCESS = 4 };
/* kind: instruction length hint for breakpoints (1 is fine), watched length for watchpoints (1/2/4/8).
 * FJ_EUNSUPPORTED if the stub does not implement this kind; FJ_ETARGET (last_err) if it refuses. */
int fj_target_bp(fj_target *t, int insert, int type, uint64_t addr, unsigned kind);

/* ---- monitor (HMP) commands via qRcmd ---- */
/* Runs a QEMU monitor command (e.g. "info registers", "savevm x") and returns its text. The target must be
 * stopped. FJ_ETARGET if the stub rejects it; FJ_EUNSUPPORTED if qRcmd is not implemented. */
int fj_target_monitor(fj_target *t, const char *cmd, char *out, size_t cap, int timeout_ms);

/* Write a register (<= 64 bits) with a 'P' packet. */
int fj_target_write_reg(fj_target *t, const char *name, uint64_t value);

/* ---- run control ---- */
int fj_target_resume(fj_target *t, int step);            /* 'c' / 's', returns immediately */
int fj_target_wait(fj_target *t, int timeout_ms, fj_stop *out); /* FJ_ETIMEOUT = still running */
int fj_target_interrupt(fj_target *t);                   /* 0x03 */
int fj_target_step(fj_target *t, fj_stop *out);
int fj_target_cont(fj_target *t, int timeout_ms, fj_stop *out);

#endif
