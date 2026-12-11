//
// an ARP packet (comes after an Ethernet header)
//

struct arp {
  uint16 hrd;
  uint16 pro;
  uint8  hln;
  uint8  pln;
} __attribute__((packed));