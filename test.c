#include <stdint.h>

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

volatile struct uart *uart = (void *)0x42001C00;

#define UART_ENABLE         0x02            /* Bit 1: Enable SERCOM5 UART */
#define UART_MODE_INT_CLK   0x04            /* Bits 4:2 = 0x1: Internal clock mode */
#define UART_DORD_LSB       (1 << 30)       /* Bit 30: Transmit LSB first */
#define UART_TXEN           (1 << 16)       /* Bit 16: Enable transmitter */

#define SYNC_ENABLE         0x02            /* Bit 1: ENABLE bit sync busy */
#define SYNC_CTRLB          0x04            /* Bit 2: CTRLB write sync busy */

#define INTFLAG_DRE         0x01            /* Bit 0: Data Register Empty */

void uart_init(void) {
  /* 1. Enable TX (8-bit frame and 1 stop bit are reset defaults) */
  uart->ctrlb = UART_TXEN;
  while (uart->syncbusy & SYNC_CTRLB);

  /* 2. Set 9600 baud @ 1 MHz */
  uart->baud = 0xD8AD;

  /* 3. Configure internal clock, LSB-first, TX on PAD[0], and enable UART */
  uart->ctrla = UART_MODE_INT_CLK | UART_DORD_LSB | UART_ENABLE;
  while (uart->syncbusy & SYNC_ENABLE);
}

void uart_send_byte(uint8_t byte) {
  while(!(uart->intflag & INTFLAG_DRE));
  uart->data = byte;
}
