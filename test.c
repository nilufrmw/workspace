#include <stdint.h>

/*
 * Sparse Register Overlays (SAMD21G17D Memory Map)
 * Only the registers touched by this driver are mapped.
 */

struct pm {
  uint8_t  pad0[0x20];
  uint32_t apbcmask;      /* 0x20: APBC peripheral bus clock mask */
};

struct gclk {
  uint8_t  pad0[0x01];
  uint8_t  status;        /* 0x01: Clock synchronization status */
  uint16_t clkctrl;       /* 0x02: Generic clock distribution control */
};

struct port {
  uint8_t  pad0[0x30];
  uint8_t  pmux[16];      /* 0x30: Peripheral multiplexing (2 pins/byte) */
  uint8_t  pincfg[32];    /* 0x40: Pin configuration (1 pin/byte) */
};

struct uart {
  uint32_t ctrla;         /* 0x00: Control A (mode, bit order, enable) */
  uint32_t ctrlb;         /* 0x04: Control B (char size, TX/RX enable) */
  uint8_t  pad0[0x04];
  uint16_t baud;          /* 0x0C: Baud rate generator value */
  uint8_t  pad1[0x0A];
  uint8_t  intflag;       /* 0x18: Interrupt / polling status flags */
  uint8_t  pad2[0x03];
  uint32_t syncbusy;      /* 0x1C: Clock-domain synchronization busy */
  uint8_t  pad3[0x08];
  uint16_t data;          /* 0x28: Transmit / receive shift data */
};

/* Memory-mapped peripheral base pointers */
volatile struct pm   *pm    = (void *)0x40000400UL;
volatile struct gclk *gclk  = (void *)0x40000C00UL;
volatile struct port *porta = (void *)0x41004400UL;
volatile struct uart *uart  = (void *)0x42001C00UL;

/* Register bitmasks */
#define PM_APBC_SERCOM5     (1UL << 7)      /* Unmask SERCOM5 on APBC bus */

#define GCLK_SYNCBUSY       (1U << 7)       /* GCLK domain sync in progress */
#define GCLK_ID_SERCOM5     (0x19U << 0)    /* SERCOM5 core clock ID (25) */
#define GCLK_CLKEN          (1U << 14)      /* Enable generic clock channel */

#define PINCFG_PMUXEN       (1U << 0)       /* Hand pin control to peripheral */
#define PMUX_FUNC_D         0x3U            /* Function D: SERCOM5 PAD[0] on PA22 */

#define UART_ENABLE         (1UL << 1)      /* Enable SERCOM5 UART */
#define UART_MODE_INT_CLK   (0x1UL << 2)    /* UART mode with internal clock */
#define UART_DORD_LSB       (1UL << 30)     /* Transmit LSB first */
#define UART_TXEN           (1UL << 16)     /* Enable transmitter */

#define SYNC_ENABLE         (1UL << 1)      /* ENABLE bit sync busy */
#define SYNC_CTRLB          (1UL << 2)      /* CTRLB write sync busy */

#define INTFLAG_DRE         (1U << 0)       /* Data Register Empty (ready to send) */

/*
 * Initialize SERCOM5 as an 8N1 transmitter on PA22 at 9600 baud (1 MHz GCLK0).
 */
void uart_init(void)
{
  /* 1. Enable the APBC bus clock for SERCOM5 */
  pm->apbcmask |= PM_APBC_SERCOM5;

  /* 2. Route GCLK0 (default 1 MHz main clock) to SERCOM5 */
  gclk->clkctrl = GCLK_ID_SERCOM5 | GCLK_CLKEN;
  while (gclk->status & GCLK_SYNCBUSY) {
  }

  /* 3. Route PA22 (Curiosity Nano CDC RX) to SERCOM5 PAD[0] (Function D) */
  porta->pmux[22 >> 1] = PMUX_FUNC_D;
  porta->pincfg[22] = PINCFG_PMUXEN;

  /* 4. Enable TX (8-bit frame and 1 stop bit are reset defaults) */
  uart->ctrlb = UART_TXEN;
  while (uart->syncbusy & SYNC_CTRLB) {
  }

  /* 5. Set 9600 baud @ 1 MHz: 65536 * (1 - 16 * 9600 / 1000000) = 0xD8AD */
  uart->baud = 0xD8ADU;

  /* 6. Configure internal clock, LSB-first, TX on PAD[0], and enable UART */
  uart->ctrla = UART_MODE_INT_CLK | UART_DORD_LSB | UART_ENABLE;
  while (uart->syncbusy & SYNC_ENABLE) {
  }
}

/*
 * Blocking polling write of a single byte.
 */
void uart_send_byte(uint8_t byte)
{
  /* Wait until the transmit data register is empty */
  while (!(uart->intflag & INTFLAG_DRE))
    ;

  /* Write byte to shift register to begin transmission */
  uart->data = byte;
}