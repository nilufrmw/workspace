#include <stdint.h>

#define LSR_TEMT 0x40; // transmitter empty

struct uart {
  volatile uint8_t dhr; // data hold register
  uint8_t ignore0[4]; // ignore 4 registers
  volatile uint8_t lsr; // line status register
  uint8_t ignore1[2]; // ignore last 2 registers
};

void uart_send_char(unsigned char data) {
  while(!((uart->lsr) & (LSR_TEMT))); // wait for transmission to end
  uart->dhr = data;
}