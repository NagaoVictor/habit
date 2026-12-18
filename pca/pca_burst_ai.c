#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

#define I2C_DEV "/dev/i2c-1"
#define PCA_ADDR 0x40
#define REG_MODE1 0x00
#define REG_LED0_ON_L 0x06

int main(void) {
    int fd = open(I2C_DEV, O_RDWR);
    if (fd < 0) { perror("open"); return EXIT_FAILURE; }
    if (ioctl(fd, I2C_SLAVE, PCA_ADDR) < 0) { perror("ioctl"); close(fd); return EXIT_FAILURE; }

    /* Garante AI=1 (0x20) e SLEEP=0 */
    uint8_t m1[2] = { REG_MODE1, 0x20 };
    if (write(fd, m1, 2) != 2) { perror("mode1"); close(fd); return EXIT_FAILURE; }

    /* Escreve LED0..LED3 (16 bytes) em uma rajada via AI */
    uint8_t buf[1 + 16];
    buf[0] = (uint8_t)(REG_LED0_ON_L | 0x80u);
    for (int ch = 0; ch < 4; ch++) {
        uint16_t off = (uint16_t)(512 * (ch + 1));
        buf[1 + 4 * ch + 0] = 0x00;
        buf[1 + 4 * ch + 1] = 0x00;
        buf[1 + 4 * ch + 2] = (uint8_t)(off & 0xFFu);
        buf[1 + 4 * ch + 3] = (uint8_t)((off >> 8) & 0x0Fu);
    }

    if (write(fd, buf, sizeof(buf)) != (ssize_t)sizeof(buf)) {
        perror("burst"); close(fd); return EXIT_FAILURE;
    }

    printf("Rajada LED0..LED3 enviada com AI=1\n");
    close(fd);
    return EXIT_SUCCESS;
}