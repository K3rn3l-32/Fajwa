#ifndef FAJWA_INFLATE_H
#define FAJWA_INFLATE_H

#include <stddef.h>
#include <stdint.h>

/* Raw DEFLATE (RFC 1951) decoder, bounds-checked, with a preset history window.
 * out[0..*outlen) already holds history that back-references may reach (zip-style streams; MSZIP blocks do
 * not use it: each block is independent).
 * Decodes one complete stream (until its final block) and appends to out; *outlen is updated.
 * *consumed (optional) = input bytes used. FJ_EPROTO on malformed data, FJ_ETOOBIG if out is too small. */
int fj_inflate(const uint8_t *in, size_t inlen, uint8_t *out, size_t outcap, size_t *outlen, size_t *consumed);

/* Extract one file from a Microsoft cabinet held in memory (as served for *.pd_ on symbol servers).
 * name == NULL: the first file. MSZIP and stored folders are supported; LZX/Quantum return FJ_EUNSUPPORTED.
 * Multi-cabinet sets are rejected. *out is malloc'd; caller frees. */
#define FJ_CAB_MAX_OUT (768u << 20)
int fj_cab_extract(const uint8_t *cab, size_t len, const char *name, uint8_t **out, size_t *outlen);
/* Does the buffer start with a cabinet header? */
int fj_cab_is_cab(const uint8_t *buf, size_t len);

#endif
