#ifndef FAJWA_CMDS_H
#define FAJWA_CMDS_H

#include "fajwa/types.h"

/* args = raw text after the command name (for expressions); argv = whitespace-split words incl. argv[0] */
typedef int (*fj_cmd_fn)(fj_ctx *ctx, int argc, char **argv, const char *args);

#define FJ_UNUSED __attribute__((unused))
#define FJ_CMD(name) static int name(fj_ctx *c FJ_UNUSED, int argc FJ_UNUSED, char **argv FJ_UNUSED, const char *args FJ_UNUSED)

typedef struct fj_cmd {
    const char *name;
    const char *args;   /* usage string after the name */
    const char *help;   /* one line */
    fj_cmd_fn fn;
    int milestone;      /* for the help screen */
} fj_cmd;

/* Command groups register themselves here; each returns its table. */
size_t fj_cmds_core(const fj_cmd **t);
size_t fj_cmds_mem(const fj_cmd **t);
size_t fj_cmds_kernel(const fj_cmd **t);
size_t fj_cmds_win(const fj_cmd **t);
size_t fj_cmds_sym(const fj_cmd **t);
size_t fj_cmds_run(const fj_cmd **t);
size_t fj_cmds_sys(const fj_cmd **t);
size_t fj_cmds_obj(const fj_cmd **t);
const fj_cmd *fj_cmd_get(size_t i);   /* NULL past the end */
const fj_cmd *fj_cmd_find(const char *name);
/* Execute one command line (no ';' splitting). Returns FJ_OK or an error already reported to ctx->out. */
int fj_cmd_exec(fj_ctx *ctx, const char *line);
/* Execute "cmd; cmd; cmd". Stops at the first failure when stop_on_error. */
int fj_cmd_batch(fj_ctx *ctx, const char *line, int stop_on_error);
const char *fj_errstr(int status);
/* Locate the kernel once (cached in ctx->kernel). quiet: do not print the failure reason. */
int fj_kernel_ensure(fj_ctx *c, int quiet);
int fj_dump_regs(fj_ctx *ctx);
int fj_print_stop(fj_ctx *ctx, const fj_stop *st);

#endif
