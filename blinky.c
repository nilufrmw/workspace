#include <stdint.h>

#define PORTB   ((volatile struct port *) 0x41004480UL)
#define LED_PIN (1UL << 10) // PB10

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

void led_init(void) {
  PORTB->DIRSET = LED_PIN; // Configure PB10 as output
}

void led_on(void) {
  PORTB->OUTCLR = LED_PIN;
}

void led_off(void) {
  PORTB->OUTSET = LED_PIN;
}

void delay(void) {
  volatile int cnt = 0;
  for(cnt = 0; cnt < 1000000; cnt++) {
    ;
  }
}

int main(void) {
  led_init();
  while(1) {
    led_on();
    delay();
    led_off();
    delay();
  }
  return 0;
}