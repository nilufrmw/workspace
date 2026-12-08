#include <stdint.h>

struct uart {
  uint8_t dhr; // data hold register
  uint8_t ignore[4]; // ignore 4 registers
  uint8_t lsr; // line status register
};