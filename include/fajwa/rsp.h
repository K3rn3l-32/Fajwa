#ifndef FAJWA_RSP_H
#define FAJWA_RSP_H

#include <stddef.h>
#include <stdint.h>

/* GDB Remote Serial Protocol: framing, escaping, ack/nack, timeouts. */

#define FJ_RSP_MAX_PACKET (256u * 1024u) /* hard cap on one raw payload */
#define FJ_RSP_RETRIES 3
#define FJ_RSP_RXBUF 4096

/* ---- pure helpers (no I/O) ---- */
int fj_rsp_checksum(const uint8_t *data, size_t len, uint8_t *out);
/* Build "$<escaped data>#cs". Escapes $ # } * with '}' ^0x20. */
int fj_rsp_encode(const uint8_t *data, size_t len, uint8_t *out, size_t cap, size_t *outlen);
/* Undo escaping and run-length encoding of a raw payload. */
int fj_rsp_decode(const uint8_t *raw, size_t rawlen, uint8_t *out, size_t cap, size_t *outlen);

/* ---- incremental byte-stream framer ---- */
enum {
    FJ_EV_NONE = 0,
    FJ_EV_ACK,      /* '+' */
    FJ_EV_NACK,     /* '-' */
    FJ_EV_INTR,     /* 0x03 */
    FJ_EV_PACKET,   /* valid $..#cs; raw payload in framer buffer */
    FJ_EV_NOTIF,    /* valid %..#cs notification */
    FJ_EV_BADSUM,   /* checksum mismatch / malformed trailer */
    FJ_EV_OVERFLOW  /* payload larger than the buffer */
};

typedef struct fj_rsp_framer {
    int state;
    int notif;
    int hi;
    uint8_t *buf;
    size_t cap;
    size_t len;
    uint8_t sum;
} fj_rsp_framer;

int fj_rsp_framer_init(fj_rsp_framer *f, uint8_t *buf, size_t cap);
int fj_rsp_framer_feed(fj_rsp_framer *f, uint8_t c, int *event);

/* ---- connection ---- */
typedef struct fj_rsp {
    int fd;
    int no_ack;
    int timeout_ms;
    char host[128];
    char port[16];
    uint8_t rx[FJ_RSP_RXBUF];
    size_t rx_pos, rx_len;
    uint8_t *raw;  /* framer payload buffer, FJ_RSP_MAX_PACKET */
    uint8_t *tx;   /* encoded frame buffer */
    size_t tx_cap;
    fj_rsp_framer framer;
} fj_rsp;

int fj_rsp_init(fj_rsp *r);
int fj_rsp_open(fj_rsp *r, const char *host, const char *port, int timeout_ms);
int fj_rsp_attach(fj_rsp *r, int fd, int timeout_ms); /* adopt an existing fd (tests) */
int fj_rsp_reconnect(fj_rsp *r);
void fj_rsp_close(fj_rsp *r);  /* closes the fd, keeps host/port for reconnect */
void fj_rsp_free(fj_rsp *r);   /* close + release buffers */

int fj_rsp_send(fj_rsp *r, const uint8_t *data, size_t len);
/* Receive one packet; out is NUL-terminated (len excludes the NUL). */
int fj_rsp_recv(fj_rsp *r, uint8_t *out, size_t cap, size_t *outlen, int timeout_ms);
int fj_rsp_transact(fj_rsp *r, const char *req, uint8_t *out, size_t cap, size_t *outlen);
int fj_rsp_send_interrupt(fj_rsp *r);

#endif
