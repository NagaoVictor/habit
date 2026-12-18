#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <time.h>
#include <unistd.h>

#define I2C_DEV "/dev/i2c-1"
#define PCA_ADDR 0x40
#define REG_MODE1 0x00
#define BIT_RESTART (1u << 7)
#define BIT_AI      (1u << 5)
#define BIT_SLEEP   (1u << 4)

int main(void) {
    int fd = open(I2C_DEV, O_RDWR);
    if (fd < 0) { perror("open"); return EXIT_FAILURE; }
    if (ioctl(fd, I2C_SLAVE, PCA_ADDR) < 0) { perror("ioctl"); close(fd); return EXIT_FAILURE; }

    uint8_t reg = REG_MODE1, mode1 = 0;
    if (write(fd, &reg, 1) != 1 || read(fd, &mode1, 1) != 1) { perror("rd"); close(fd); return EXIT_FAILURE; }

    if (mode1 & BIT_RESTART) {
        uint8_t wake[2] = { REG_MODE1, (uint8_t)((mode1 & ~BIT_SLEEP) | BIT_AI) };
        write(fd, wake, 2);

        struct timespec ts = { .tv_sec = 0, .tv_nsec = 600000L };
        nanosleep(&ts, NULL);

        uint8_t restart[2] = { REG_MODE1, (uint8_t)(wake[1] | BIT_RESTART) };
        write(fd, restart, 2);
        printf("RESTART executado\n");
    } else {
        printf("RESTART nao pendente (MODE1=0x%02X)\n", mode1);
    }

    close(fd);
    return EXIT_SUCCESS;
}