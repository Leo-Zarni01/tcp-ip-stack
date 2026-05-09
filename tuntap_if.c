#include <errno.h>
#include <fcntl.h>
#include <stdio.h> #include <string.h> #include <sys/fcntl.h>
#include <sys/ioctl.h>

#define CLEAR(x) memset(&(x), 0, sizeof(x));

static int tun_alloc(char *dev) {
  struct ifreq ifr;
  int file_descriptor, err;

  if ((file_descriptor = open("/dev/net/tap", O_RDWR)) < 0) {
    perror("Cannot open TUN/TAP dev\n"
           "Make sure one exists with "
           "'$ mknod /dev/net/tap c 10 200");
  }

  CLEAR(ifr);
  /* Flags: IFF_TUN - TUN device (no Ethernet headers)
   *     IFF_TAP - TAP device
   *     IFF_NO_PI - Do not provide packet information
   */
  ifr.ifr_flags = IFF_TAP | IFF_NO_PI;
  if (*dev) {
    strncpy(ifr.ifr_name, dev, IFNAMSIZ);
  }

  if ((err = ioctl(file_descriptor, TUNSETIFF, (void *)&ifr)) < 0) {
    perror("ERR: Could not ioctl tun: %s\n", strerror(errno));
    close(file_descriptor);
    return err;
  }
}
