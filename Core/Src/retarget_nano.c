#include <stdarg.h>
#include <stdint.h>

#include "usart.h"   // CubeMX-generated: declares extern UART_HandleTypeDef huart2

#define NANOPRINTF_IMPLEMENTATION
#include "npf_config.h"

#define TX_CHUNK 64

extern UART_HandleTypeDef hlpuart1;


/* Per-call context: each printf() gets its own small buffer on the stack,
 * so concurrent calls never share state. */
typedef struct {
    UART_HandleTypeDef *huart;
    uint16_t len;
    uint8_t buf[TX_CHUNK];
} tx_ctx_t;

static void tx_flush(tx_ctx_t *c) {
    if (c->len > 0) {
        HAL_UART_Transmit(c->huart, c->buf, c->len, HAL_MAX_DELAY);
        c->len = 0;
    }
}

static void tx_push(tx_ctx_t *c, uint8_t b) {
    c->buf[c->len++] = b;
    if (c->len == TX_CHUNK) {
        tx_flush(c);
    }
}

/* nanoprintf calls this once per output character. */
static void tx_putc(int ch, void *ctx) {
    if (ch == '\n') {
        tx_push(ctx, '\r');   // serial terminals want CRLF
    }
    tx_push(ctx, (uint8_t)ch);
}

int printf(const char *fmt, ...) {
    tx_ctx_t ctx = { .huart = &hlpuart1, .len = 0 };

    va_list args;
    va_start(args, fmt);
    int n = npf_vpprintf(tx_putc, &ctx, fmt, args);
    va_end(args);

    tx_flush(&ctx);
    return n;
}