#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

#define I2C_DEV "/dev/i2c-1"
#define PCA_ADDR 0x40
#define REG_MODE2 0x01

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "uso: %s <invert_0_1> <totem_pole_0_1>\n", argv[0]);
        return EXIT_FAILURE;
    }
    uint8_t invrt = (atoi(argv[1]) != 0) ? (1u << 4) : 0u;
    uint8_t outdrv = (atoi(argv[2]) != 0) ? (1u << 2) : 0u;
    uint8_t mode2 = (uint8_t)(invrt | outdrv);

    int fd = open(I2C_DEV, O_RDWR);
    if (fd < 0) { perror("open"); return EXIT_FAILURE; }
    if (ioctl(fd, I2C_SLAVE, PCA_ADDR) < 0) { perror("ioctl"); close(fd); return EXIT_FAILURE; }

    uint8_t pkt[2] = { REG_MODE2, mode2 };
    if (write(fd, pkt, 2) != 2) { perror("mode2"); close(fd); return EXIT_FAILURE; }

    printf("MODE2 = 0x%02X\n", mode2);
    close(fd);
    return EXIT_SUCCESS;
}