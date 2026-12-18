#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

#define I2C_DEV "/dev/i2c-1"
#define PCA_ADDR 0x40
#define REG_LED0_ON_L 0x06

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "uso: %s <canal_0_15> <on_0_4095> <off_0_4095>\n", argv[0]);
        return EXIT_FAILURE;
    }
    uint8_t ch = (uint8_t)atoi(argv[1]);
    uint16_t on = (uint16_t)(atoi(argv[2]) & 0x0FFF);
    uint16_t off = (uint16_t)(atoi(argv[3]) & 0x0FFF);
    if (ch > 15) return EXIT_FAILURE;

    int fd = open(I2C_DEV, O_RDWR);
    if (fd < 0) { perror("open"); return EXIT_FAILURE; }
    if (ioctl(fd, I2C_SLAVE, PCA_ADDR) < 0) { perror("ioctl"); close(fd); return EXIT_FAILURE; }

    uint8_t base = (uint8_t)(REG_LED0_ON_L + 4u * ch);
    uint8_t pkt[5] = {
        (uint8_t)(base | 0x80u), /* AI ligado para os 4 bytes */
        (uint8_t)(on & 0xFFu),
        (uint8_t)((on >> 8) & 0x0Fu),
        (uint8_t)(off & 0xFFu),
        (uint8_t)((off >> 8) & 0x0Fu)
    };

    if (write(fd, pkt, sizeof(pkt)) != (ssize_t)sizeof(pkt)) {
        perror("write pwm"); close(fd); return EXIT_FAILURE;
    }

    printf("ch=%u ON=%u OFF=%u\n", ch, on, off);
    close(fd);
    return EXIT_SUCCESS;
}