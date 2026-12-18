#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

#define I2C_BUS      "/dev/i2c-1"
#define PCA9685_ADDR 0x40

#define PCA9685_MODE1    0x00
#define PCA9685_PRESCALE 0xFE
#define PCA9685_LED0_ON  0x06

#define CH_R 0
#define CH_G 1
#define CH_B 2

#define PWM_MIN 0
#define PWM_MAX 4095

static struct termios orig_termios;

static void sleep_us(long us) {
    struct timespec req = {
        .tv_sec  = us / 1000000L,
        .tv_nsec = (us % 1000000L) * 1000L
    };
    while (nanosleep(&req, &req) == -1 && errno == EINTR) {}
}

static void disable_raw_mode(void) {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}

static void enable_raw_mode(void) {
    tcgetattr(STDIN_FILENO, &orig_termios);
    atexit(disable_raw_mode);

    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

static int write_reg(int fd, uint8_t reg, uint8_t val) {
    uint8_t buf[2] = { reg, val };
    if (write(fd, buf, 2) != 2) {
        perror("[!] Erro ao escrever registrador I2C");
        return -1;
    }
    return 0;
}

static int set_pwm(int fd, int ch, uint16_t on, uint16_t off) {
    uint8_t base = (uint8_t)(PCA9685_LED0_ON + 4 * ch);
    uint8_t buf[5] = {
        base,
        (uint8_t)(on & 0xFF),
        (uint8_t)((on >> 8) & 0x0F),
        (uint8_t)(off & 0xFF),
        (uint8_t)((off >> 8) & 0x0F)
    };
    if (write(fd, buf, 5) != 5) {
        perror("[!] Erro ao escrever PWM no PCA9685");
        return -1;
    }
    return 0;
}

static void pca9685_init_led(int fd) {
    write_reg(fd, PCA9685_MODE1, 0x00); // Reset
    sleep_us(1000);
    write_reg(fd, PCA9685_MODE1, 0x10); // SLEEP (obrigatório antes de alterar PRE_SCALE)
    sleep_us(5000);
    /*
     * Formula: prescale = round(25MHz / (4096 * freq)) - 1
     * Para ~1000 Hz: 25000000 / (4096 * 1000) - 1 ≈ 5
     * (Se usar servo ao mesmo tempo, volte para 121 -> ~50 Hz)
     */
    write_reg(fd, PCA9685_PRESCALE, 5);
    write_reg(fd, PCA9685_MODE1, 0xA0); // Auto-Increment + Restart
    sleep_us(10000);
}

static int clamp_pwm(int val) {
    if (val < PWM_MIN) return PWM_MIN;
    if (val > PWM_MAX) return PWM_MAX;
    return val;
}

static void update_rgb(int fd, int r, int g, int b) {
    set_pwm(fd, CH_R, 0, (uint16_t)r);
    set_pwm(fd, CH_G, 0, (uint16_t)g);
    set_pwm(fd, CH_B, 0, (uint16_t)b);
}

int main(void) {
    int fd = open(I2C_BUS, O_RDWR);
    if (fd < 0 || ioctl(fd, I2C_SLAVE, PCA9685_ADDR) < 0) {
        perror("[!] Erro I2C");
        return 1;
    }

    pca9685_init_led(fd);

    int r = 0, g = 0, b = 0;
    int step = 256; // 16 passos de 0 a 4095

    update_rgb(fd, r, g, b);
    enable_raw_mode();

    printf("====================================================\n");
    printf("   CONTROLE DE BRILHO RGB - PCA9685 (TERMIOS)       \n");
    printf("====================================================\n");
    printf(" [R/r] Vermelho +/-  | [G/g] Verde +/-              \n");
    printf(" [B/b] Azul +/-      | [+/-] Passo (atual: %d)      \n", step);
    printf(" [0]   Apagar tudo   | [Q]   Sair                   \n");
    printf("----------------------------------------------------\n");

    char c;
    while (read(STDIN_FILENO, &c, 1) == 1) {
        if (c == 'q' || c == 'Q') {
            break;
        } else if (c == 'R') {
            r = clamp_pwm(r + step);
        } else if (c == 'r') {
            r = clamp_pwm(r - step);
        } else if (c == 'G') {
            g = clamp_pwm(g + step);
        } else if (c == 'g') {
            g = clamp_pwm(g - step);
        } else if (c == 'B') {
            b = clamp_pwm(b + step);
        } else if (c == 'b') {
            b = clamp_pwm(b - step);
        } else if (c == '+') {
            step = (step < 1024) ? step * 2 : 1024;
        } else if (c == '-') {
            step = (step > 16) ? step / 2 : 16;
        } else if (c == '0') {
            r = g = b = 0;
        }

        update_rgb(fd, r, g, b);

        printf("\r[RGB] R: %-4d | G: %-4d | B: %-4d | Step: %-4d   ",
               r, g, b, step);
        fflush(stdout);
    }

    // Apaga todos os LEDs ao sair
    update_rgb(fd, 0, 0, 0);
    close(fd);
    printf("\n[+] Programa encerrado.\n");
    return 0;
}