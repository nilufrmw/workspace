#include <stdint.h>

struct port {
  volatile uint32_t dir;
  volatile uint32_t dirtgl;
  volatile uint32_t dirclr;
  volatile uint32_t dirset;
  volatile uint32_t out;
  volatile uint32_t outtgl;
  volatile uint32_t outclr;
  volatile uint32_t outset;
  volatile uint32_t in;
};