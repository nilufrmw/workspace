#include <stdint.h>

#define UART     ((struct uart *) 0x1000)

// transmitter empty
#define LSR_TEMT 0x40 

struct uart {
  volatile uint8_t dhr; // data hold register
  uint8_t ignore0[4]; // ignore 4 registers
  volatile uint8_t lsr; // line status register
  uint8_t ignore1[2]; // ignore last 2 registers
};

void uart_send_char(unsigned char data) {
  while(!((UART->lsr) & (LSR_TEMT))); // wait for transmission to end
  uart->dhr = data;
}