/*
Unix line printer (LP11 by DEC) driver implementing 
from scratch as an educational exercise.

Author: Nihal
Created on: 8th Dec 2026
*/

#define CR 015 // Carriage Return
#define PF 012 // Paper Feed
#define FF 014 // Form Feed

struct lp {
  uint8_t lpdb; // line print data buffer
};