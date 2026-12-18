#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

#define I2C_DEV "/dev/i2c-1"
#define SWRST_ADDR 0x00
#define SWRST_CMD  0x06

int main(void) {
    int fd = open(I2C_DEV, O_RDWR);
    if (fd < 0) { perror("open"); return EXIT_FAILURE; }
    if (ioctl(fd, I2C_SLAVE, SWRST_ADDR) < 0) { perror("ioctl"); close(fd); return EXIT_FAILURE; }

    uint8_t cmd = SWRST_CMD;
    if (write(fd, &cmd, 1) != 1) {
        perror("swrst"); close(fd); return EXIT_FAILURE;
    }

    printf("SWRST enviado\n");
    close(fd);
    return EXIT_SUCCESS;
}