#ifndef FAJWA_UTIL_H
#define FAJWA_UTIL_H

#include <stddef.h>
#include <stdint.h>

/* Status codes. Every fajwa function returns FJ_OK (0) or a negative value. */
enum {
    FJ_OK = 0,
    FJ_EINVAL = -1,      /* bad argument */
    FJ_EIO = -2,         /* socket / OS error */
    FJ_ETIMEOUT = -3,    /* no data within the deadline */
    FJ_EPROTO = -4,      /* malformed data from the peer */
    FJ_ENOMEM = -5,
    FJ_ENOTFOUND = -6,
    FJ_ERANGE = -7,      /* offset/length outside a buffer */
    FJ_ECLOSED = -8,     /* peer closed the connection */
    FJ_ETOOBIG = -9,     /* data does not fit the caller's / protocol limit */
    FJ_EBUSY = -10,      /* target is running; operation needs it stopped */
    FJ_EUNSUPPORTED = -11,
    FJ_ECHECKSUM = -12,  /* repeated bad packet checksums */
    FJ_ETARGET = -13,    /* target replied with an Exx error */
    FJ_EFAULT = -14,     /* memory could not be read */
    FJ_EPAGE = -15,      /* page not present / paging fault during a walk */
    FJ_ENONCANON = -16,  /* non-canonical virtual address */
    FJ_ELIMIT = -17,     /* walk limit / cycle detected */
    FJ_EMISMATCH = -18   /* symbol file does not belong to the image */
};

int fj_strerror(int status, const char **msg);
/* Convenience: message string for a status (never NULL). */
const char *fj_errstr_pub(int status);

int fj_hex_nibble(int c, int *val);
/* Decode n hex chars (n must be even) into out. */
int fj_hex_decode(const char *s, size_t n, uint8_t *out, size_t cap, size_t *outlen);
/* out must hold 2*n+1 bytes; NUL-terminated. */
int fj_hex_encode(const uint8_t *in, size_t n, char *out, size_t cap);
/* Parse 1..16 hex digits as a big-endian number ("1a2b" == 0x1a2b). */
int fj_parse_hex_u64(const char *s, size_t n, uint64_t *out);
/* Load n (1..8) little-endian bytes. */
int fj_le_load(const uint8_t *p, size_t n, uint64_t *out);
int fj_now_ms(int64_t *out);

#endif
