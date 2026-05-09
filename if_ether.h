#include <cstdint>
struct ethernet_header {
  unsigned char destination_mac[6];
  unsigned char source_mac[6];
  uint16_t ethertype;
  unsigned char payload[];
} __attribute__((packed));
