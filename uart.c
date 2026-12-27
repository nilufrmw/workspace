#include <stdint.h>

#define TR_EMPTY 0x40 /* transmitter empty */

struct uart {
  volatile uint8_t dhr; // data hold register
  uint8_t  pad0[4];
  volatile uint8_t lsr; // line status register
  uint8_t  pad[2];
};

void uart_send_byte(uint8_t byte) {
  while(!((uart->lsr) & (TR_EMPTY))); // wait for transmission to end
  uart->dhr = byte;
}
