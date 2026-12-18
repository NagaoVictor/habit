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
#define REG_PRE_SCALE 0xFE

static int wr_reg(int fd, uint8_t reg, uint8_t val) {
    uint8_t buf[2] = { reg, val };
    return (write(fd, buf, 2) == 2) ? 0 : -1;
}

static int rd_reg(int fd, uint8_t reg, uint8_t *val) {
    return (write(fd, &reg, 1) == 1 && read(fd, val, 1) == 1) ? 0 : -1;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "uso: %s <prescale_0x03_a_0xFF>\n", argv[0]);
        return EXIT_FAILURE;
    }
    uint8_t prescale = (uint8_t)strtoul(argv[1], NULL, 0);

    int fd = open(I2C_DEV, O_RDWR);
    if (fd < 0) { perror("open"); return EXIT_FAILURE; }
    if (ioctl(fd, I2C_SLAVE, PCA_ADDR) < 0) { perror("ioctl"); close(fd); return EXIT_FAILURE; }

    uint8_t mode1 = 0, old_ps = 0, new_ps = 0;
    rd_reg(fd, REG_MODE1, &mode1);
    rd_reg(fd, REG_PRE_SCALE, &old_ps);

    wr_reg(fd, REG_MODE1, (uint8_t)((mode1 & ~(1u << 7)) | (1u << 4)));
    wr_reg(fd, REG_PRE_SCALE, prescale);
    wr_reg(fd, REG_MODE1, (uint8_t)(mode1 & ~(1u << 4)));

    struct timespec ts = { .tv_sec = 0, .tv_nsec = 600000L };
    nanosleep(&ts, NULL);

    rd_reg(fd, REG_PRE_SCALE, &new_ps);
    printf("PRE_SCALE: 0x%02X -> 0x%02X\n", old_ps, new_ps);

    close(fd);
    return EXIT_SUCCESS;
}