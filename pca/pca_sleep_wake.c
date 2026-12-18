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
#define BIT_SLEEP (1u << 4)
#define BIT_AI    (1u << 5)

static void sleep_us(long us) {
    struct timespec ts = { .tv_sec = us / 1000000L, .tv_nsec = (us % 1000000L) * 1000L };
    while (nanosleep(&ts, &ts) != 0) {}
}

static int wr_reg(int fd, uint8_t reg, uint8_t val) {
    uint8_t buf[2] = { reg, val };
    return (write(fd, buf, 2) == 2) ? 0 : -1;
}

static int rd_reg(int fd, uint8_t reg, uint8_t *val) {
    return (write(fd, &reg, 1) == 1 && read(fd, val, 1) == 1) ? 0 : -1;
}

int main(void) {
    int fd = open(I2C_DEV, O_RDWR);
    if (fd < 0) { perror("open"); return EXIT_FAILURE; }
    if (ioctl(fd, I2C_SLAVE, PCA_ADDR) < 0) { perror("ioctl"); close(fd); return EXIT_FAILURE; }

    uint8_t mode1 = 0;
    if (rd_reg(fd, REG_MODE1, &mode1) < 0) { perror("rd"); close(fd); return EXIT_FAILURE; }

    /* Dormir */
    if (wr_reg(fd, REG_MODE1, (uint8_t)(mode1 | BIT_SLEEP)) < 0) { perror("sleep"); close(fd); return EXIT_FAILURE; }
    rd_reg(fd, REG_MODE1, &mode1);
    printf("SLEEP=1 -> MODE1=0x%02X\n", mode1);

    sleep_us(100000);

    /* Acordar + AI */
    uint8_t wake = (uint8_t)((mode1 & ~BIT_SLEEP) | BIT_AI);
    if (wr_reg(fd, REG_MODE1, wake) < 0) { perror("wake"); close(fd); return EXIT_FAILURE; }
    sleep_us(600);
    rd_reg(fd, REG_MODE1, &mode1);
    printf("SLEEP=0 -> MODE1=0x%02X\n", mode1);

    close(fd);
    return EXIT_SUCCESS;
}