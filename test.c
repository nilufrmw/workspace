#include <stdint.h>

#define F_CPU           1000000UL
#define DEFAULT_BAUD    9600UL

/*
 * Sparse Register Overlays (SAMD21G17D Memory Map)
 */

struct pm_regs {
    uint8_t  _pad0[0x20];
    uint32_t apbcmask;      /* 0x20 */
};

struct gclk_regs {
    uint8_t  _pad0[0x01];
    uint8_t  status;        /* 0x01 */
    uint16_t clkctrl;       /* 0x02 */
};

struct port_regs {
    uint8_t  _pad0[0x08];
    uint32_t dirset;        /* 0x08 */
    uint8_t  _pad1[0x24];
    uint8_t  pmux[16];      /* 0x30 */
    uint8_t  pincfg[32];    /* 0x40 */
};

struct usart_regs {
    uint32_t ctrla;         /* 0x00 */
    uint32_t ctrlb;         /* 0x04 */
    uint8_t  _pad0[0x04];
    uint16_t baud;          /* 0x0C */
    uint8_t  _pad1[0x0A];
    uint8_t  intflag;       /* 0x18 */
    uint8_t  _pad2[0x03];
    uint32_t syncbusy;      /* 0x1C */
    uint8_t  _pad3[0x08];
    uint16_t data;          /* 0x28 */
};

/* Peripheral Base Pointers */
static volatile struct pm_regs    * const pm      = (void *)0x40000400UL;
static volatile struct gclk_regs  * const gclk    = (void *)0x40000C00UL;
static volatile struct port_regs  * const porta   = (void *)0x41004400UL;
static volatile struct usart_regs * const sercom5 = (void *)0x42001C00UL;

/* Power Manager (PM) Bits */
#define PM_APBC_SERCOM5     (1UL << 7)

/* Generic Clock Controller (GCLK) Bits */
#define GCLK_SYNCBUSY       (1U << 7)
#define GCLK_ID_SERCOM5     (0x19U << 0)
#define GCLK_CLKEN          (1U << 14)

/* Port Controller (PORT) Bits */
#define PORT_PA22           (1UL << 22)
#define PINCFG_PMUXEN       (1U << 0)
#define PMUX_FUNC_D         0x3U

/* SERCOM USART Bits */
#define USART_SWRST         (1UL << 0)
#define USART_ENABLE        (1UL << 1)
#define USART_MODE_INT_CLK  (0x1UL << 2)
#define USART_DORD_LSB      (1UL << 30)
#define USART_TXEN          (1UL << 16)

#define SYNC_SWRST          (1UL << 0)
#define SYNC_ENABLE         (1UL << 1)
#define SYNC_CTRLB          (1UL << 2)

#define INTFLAG_DRE         (1U << 0)

/*
 * Driver Functions
 */

void uart_init(void)
{
    /* Enable SERCOM5 bus clock and route GCLK0 (1 MHz) */
    pm->apbcmask |= PM_APBC_SERCOM5;

    gclk->clkctrl = GCLK_ID_SERCOM5 | GCLK_CLKEN;
    while (gclk->status & GCLK_SYNCBUSY)
        ;

    /* Mux PA22 -> SERCOM5 PAD[0] (Function D) */
    porta->dirset = PORT_PA22;
    porta->pmux[22 >> 1] = (porta->pmux[22 >> 1] & 0xF0U) | PMUX_FUNC_D;
    porta->pincfg[22] = PINCFG_PMUXEN;

    /* Reset and configure 8N1 transmitter */
    sercom5->ctrla = USART_SWRST;
    while (sercom5->syncbusy & SYNC_SWRST)
        ;

    sercom5->ctrla = USART_MODE_INT_CLK | USART_DORD_LSB;
    sercom5->ctrlb = USART_TXEN;
    while (sercom5->syncbusy & SYNC_CTRLB)
        ;

    sercom5->baud = (uint16_t)(65536ULL * (F_CPU - 16ULL * DEFAULT_BAUD) / F_CPU);

    sercom5->ctrla |= USART_ENABLE;
    while (sercom5->syncbusy & SYNC_ENABLE)
        ;
}

void send_byte(uint8_t byte) {
    while (!(sercom5->intflag & INTFLAG_DRE))
        ;
    sercom5->data = byte;
}
