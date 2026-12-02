#include <stdint.h>

struct port {
  volatile uint32_t DIR;     /* Offset 0x00: Data Direction */
  volatile uint32_t DIRTGL;  /* Offset 0x04: Data Direction Toggle */
  volatile uint32_t DIRCLR;  /* Offset 0x08: Data Direction Clear */
  volatile uint32_t DIRSET;  /* Offset 0x0C: Data Direction Set */
  volatile uint32_t OUT;     /* Offset 0x10: Data Output Value */
  volatile uint32_t OUTTGL;  /* Offset 0x14: Data Output Value Toggle */
  volatile uint32_t OUTCLR;  /* Offset 0x18: Data Output Value Clear */
  volatile uint32_t OUTSET;  /* Offset 0x1C: Data Output Value Set */
  volatile uint32_t IN;      /* Offset 0x20: Data Input Value */
};

#define PORTB   ((volatile struct port *)0x41004480UL)

#define LED_PIN (1UL << 10) // PB10

void led_init(void) {
  PORTB->DIRSET = LED_PIN; // Configure PB10 as output
}

void led_on(void) {
  PORTB->OUTCLR = LED_PIN; // LED ON
}

void led_off(void) {
  PORTB->OUTSET = LED_PIN; // LED OFF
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