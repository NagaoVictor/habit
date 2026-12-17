#include <stdio.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

#define PCA9685_I2C_BUS "/dev/i2c-1"
#define PCA9685_ADDR 0x40
#define PCA9685_MODE1 0x00
#define PCA9685_PRESCALE 0xFE
#define PCA9685_LED0_ON 0x06

# Faz o PCA dormir por alguns instantes em microsegundos
static inline void pca_sleep_us(long us){
	struct timespec req = {
		.tv_sec = us / 1000000L,
		.tv_nsec = (us % 1000000L) * 1000L
	};
	while (nanosleep(&req, &req) == -1){}
}


static inline int pca_write_reg(int fd, uint8_t reg, uint8_t val){
	uint8_t buf[2] = {reg, val};
	if (write(fd, buf, 2) != 2){
		perror("[!] PCA9685 write_reg");
		return -1;
	}
	return 0;
}
