#ifndef FAJWA_REPL_H
#define FAJWA_REPL_H

#include "fajwa/types.h"

/* Read commands from `in` until EOF or 'q'. interactive: line editing (readline) with history and tab completion
 * when `in` is a terminal, Ctrl-C at the prompt clears the line, Ctrl-C while the guest runs breaks in. */
int fj_repl(fj_ctx *ctx, FILE *in, int interactive);

/* Run commands from a script: blank lines and lines starting with '#' or '*' are skipped, ';' separates commands on a
 * line. Failed commands are reported as "name:line: ..." and execution continues. Returns the number of failures. */
int fj_run_script(fj_ctx *ctx, FILE *in, const char *name, int echo);
/* Run ~/.fajwarc ($FAJWA_RC overrides) if it exists. Returns failures, or -1 if there is none. */
int fj_load_rc(fj_ctx *ctx);

/* Set by the Ctrl-C handler during run control; polled by commands that can run for a long time. */
int fj_repl_interrupted(void);
void fj_repl_clear_interrupt(void);

#endif
