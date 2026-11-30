#ifndef FAJWA_API_H
#define FAJWA_API_H

/* Flat, ABI-stable entry points for language bindings (see python/fajwa.py). Everything is plain C types; the
 * context is an opaque pointer. Functions return 0 (FJ_OK) or a negative FJ_E* status; fj_strerror() names it. */
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct fj_ctx fj_api_t;

const char *fj_api_version(void);
const char *fj_api_strerror(int status);

/* Connect to a QEMU gdbstub. On failure returns NULL and writes a message into err. The guest runs again on close. */
fj_api_t *fj_api_open(const char *host, const char *port, int timeout_ms, char *err, size_t errcap);
void fj_api_close(fj_api_t *c);

/* Run a debugger command line ("!process 0 0", "dt nt!_EPROCESS 0x..."); its output is copied into out (NUL-terminated,
 * truncated to cap). Returns the command's status. */
int fj_api_exec(fj_api_t *c, const char *cmd, char *out, size_t cap);

int fj_api_reg(fj_api_t *c, const char *name, uint64_t *value);
int fj_api_eval(fj_api_t *c, const char *expr, uint64_t *value);
/* Reads as much as possible: *got = bytes read; returns FJ_OK only if all len bytes were read. */
int fj_api_read_virt(fj_api_t *c, uint64_t va, void *buf, size_t len, size_t *got);
int fj_api_read_phys(fj_api_t *c, uint64_t pa, void *buf, size_t len);
/* Translate through the current page tables; *pa and *page_size are set on success. */
int fj_api_vtop(fj_api_t *c, uint64_t va, uint64_t *pa, uint64_t *page_size);

#ifdef __cplusplus
}
#endif

#endif
