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

int main(void) {
    int fd = open(I2C_DEV, O_RDWR);
    if (fd < 0) { perror("open"); return EXIT_FAILURE; }
    if (ioctl(fd, I2C_SLAVE, PCA_ADDR) < 0) { perror("ioctl"); close(fd); return EXIT_FAILURE; }

    uint8_t reg = REG_MODE1, val = 0;
    if (write(fd, &reg, 1) != 1 || read(fd, &val, 1) != 1) {
        perror("i2c rw"); close(fd); return EXIT_FAILURE;
    }

    printf("MODE1 = 0x%02X\n", val);
    close(fd);
    return EXIT_SUCCESS;
}