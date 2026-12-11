// 
// an Ethernet packet header, from net lab's
// kernel/net.h
// 

#define ETHADDR_LEN 6

struct eth {
  uint8 dhost[ETHADDR_LEN];
  uint8 shost[ETHADDR_LEN];
  uint16 type;
} __attribute__((packed));

#define ETHTYPE_IP  0x800 // Internet protocol
#define ETHTYPE_ARP 0x806 // Address resolution protocol