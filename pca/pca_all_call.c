#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

#define I2C_DEV "/dev/i2c-1"
#define ALLCALL_ADDR 0x70
#define REG_ALL_LED_ON_L 0xFA

int main(int argc, char **argv) {
    if (argc != 2 || (argv[1][0] != '0' && argv[1][0] != '1')) {
        fprintf(stderr, "uso: %s <0|1>  (0=FULL_OFF, 1=FULL_ON)\n", argv[0]);
        return EXIT_FAILURE;
    }
    int full_on = (argv[1][0] == '1');

    int fd = open(I2C_DEV, O_RDWR);
    if (fd < 0) { perror("open"); return EXIT_FAILURE; }
    if (ioctl(fd, I2C_SLAVE, ALLCALL_ADDR) < 0) { perror("ioctl"); close(fd); return EXIT_FAILURE; }

    uint8_t pkt[5] = {
        (uint8_t)(REG_ALL_LED_ON_L | 0x80u),
        0x00,
        full_on ? 0x10u : 0x00u, /* ALL_LED_ON_H: bit 4 = FULL_ON */
        0x00,
        full_on ? 0x00u : 0x10u  /* ALL_LED_OFF_H: bit 4 = FULL_OFF */
    };

    if (write(fd, pkt, sizeof(pkt)) != (ssize_t)sizeof(pkt)) {
        perror("allcall write"); close(fd); return EXIT_FAILURE;
    }

    printf("ALLCALL %s\n", full_on ? "FULL_ON" : "FULL_OFF");
    close(fd);
    return EXIT_SUCCESS;
}