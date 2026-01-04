/**
 * @file display_spi.h
 * @brief segment display connected via SPI
 * @author stefan@gruenzinger.at
 * @author Adrian Helfer
 * @date 02.01.2026
 */

#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/types.h>
#include <linux/spi/spidev.h>
#include <memory.h>
#include <stdio.h>

#include "display_spi.h"

static int s_fd = -1;

//  ---     a
// |\|/|  fghjb
//  - -    p k
// |/|\|  enmlc
//  ---.    d .

const uint16_t character_patterns[] = {
//  kjahbgfc deplmn.
  0b0000000000000000,
  0b1101010000011110,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000,
  0b0000000000000000, /* (space) */
  0b0000100100000001, /* ! */
  0b0001100000000000, /* " */
  0b1001100101010100, /* # */
  0b1011001101010100, /* $ */
  0b1101011100011110, /* % */
  0b0011010001111000, /* & */
  0b0001000000000000, /* ' */
  0b0100000000001000, /* ( */
  0b0000010000000010, /* ) */
  0b1101010000011110, /* * */
  0b1001000000010100, /* + */
  0b0000000000000010, /* , */
  0b1000000000010000, /* - */
  0b0000000000000001, /* . */
  0b0100000000000010, /* / */
  0b0110101101100010, /* 0 */
  0b0100100100000000, /* 1 */
  0b1010100001110000, /* 2 */
  0b1010100101000000, /* 3 */
  0b1000101100010000, /* 4 */
  0b0010001001011000, /* 5 */
  0b1010001101110000, /* 6 */
  0b0010100100000000, /* 7 */
  0b1010101101110000, /* 8 */
  0b1010101101010000, /* 9 */
  0b0001000000000100, /* : */
  0b0001000000000010, /* ; */
  0b0100000000011000, /* < */
  0b1000000001010000, /* = */
  0b1000010000000010, /* > */
  0b1010100000000101, /* ? */
  0b1011101001100000, /* @ */
  0b1010101100110000, /* A */
  0b1011100101000100, /* B */
  0b0010001001100000, /* C */
  0b0011100101000100, /* D */
  0b0010001001110000, /* E */
  0b0010001000110000, /* F */
  0b1010001101100000, /* G */
  0b1000101100110000, /* H */
  0b0011000001000100, /* I */
  0b0000100101100000, /* J */
  0b0100001000111000, /* K */
  0b0000001001100000, /* L */
  0b0100111100100000, /* M */
  0b0000111100101000, /* N */
  0b0010101101100000, /* O */
  0b1010101000110000, /* P */
  0b0010101101101000, /* Q */
  0b1010101000111000, /* R */
  0b1010001101010000, /* S */
  0b0011000000000100, /* T */
  0b0000101101100000, /* U */
  0b0100001000100010, /* V */
  0b0000101100101010, /* W */
  0b0100010000001010, /* X */
  0b1000101101010000, /* Y */
  0b0110000001000010, /* Z */
  0b0010001001100000, /* [ */
  0b0000010000001000, /* \ */
  0b0010100101000000, /* ] */
  0b0000000000001010, /* ^ */
  0b0000000001000000, /* _ */
  0b0000010000000000, /* ` */
  0b0000000001110100, /* a */
  0b0000001001111000, /* b */
  0b1000000001110000, /* c */
  0b1000100101000010, /* d */
  0b0000000001110010, /* e */
  0b1100000000010100, /* f */
  0b1100100101000000, /* g */
  0b0000001000110100, /* h */
  0b0000000000000100, /* i */
  0b0001000000100010, /* j */
  0b0101000000001100, /* k */
  0b0000001000100000, /* l */
  0b1000000100110100, /* m */
  0b0000000000110100, /* n */
  0b1000000101110000, /* o */
  0b0000011000110000, /* p */
  0b1100100100000000, /* q */
  0b0000000000110000, /* r */
  0b1000000001001000, /* s */
  0b0000001001110000, /* t */
  0b0000000101100000, /* u */
  0b0000000000100010, /* v */
  0b0000000100101010, /* w */
  0b0100010000001010, /* x */
  0b1001100101000000, /* y */
  0b0000000001010010, /* z */
  0b0010010001010010, /* { */
  0b0001000000000100, /* | */
  0b1110000001001000, /* } */
  0b1100000000010010, /* ~ */
  0b0000000000000000, /* (del) */
};

static uint16_t pattern(char c) {
    unsigned char uc = (unsigned char)c;
    if (uc > 127) return 0;
    return character_patterns[uc];
}

static ssize_t display_text(int fd, const char *str, size_t n) {
    if (n < 1) return 0;

    if (n > DISPLAY_NUM_LINES * DISPLAY_LINE_LENGTH) 
        n = DISPLAY_NUM_LINES * DISPLAY_LINE_LENGTH;

    uint16_t chars[DISPLAY_NUM_LINES * DISPLAY_LINE_LENGTH];
    
    for (ssize_t i = (ssize_t)n - 1; i >= 0; i--) {
        chars[n - 1 - i] = pattern(str[i]);
    }

    if (write(fd, chars, n*2) < 0) {
        perror("write(spi)");
        return -1;
    }
    return (ssize_t)n;
}

void display_spi_init(void)
{
    s_fd = open("/dev/spidev0.0", O_WRONLY);
    if (s_fd < 0) {
        perror("open(/dev/spidev0.0)");
        return;
    }

    unsigned char mode = SPI_MODE_0;
    if (ioctl(s_fd, SPI_IOC_WR_MODE, &mode) < 0) {
        perror("SPI_IOC_WR_MODE");
        close(s_fd);
        return;
    }

    unsigned long max_speed = 100000; // Hz
    if (ioctl(s_fd, SPI_IOC_WR_MAX_SPEED_HZ, &max_speed) < 0) {
        perror("SPI_IOC_WR_MAX_SPEED_HZ");
        close(s_fd);
        return;
    }
}

void display_spi_refresh(const display_state_t* state)
{
    if (s_fd < 0)
        return;

    static char current_output[DISPLAY_NUM_LINES * DISPLAY_LINE_LENGTH] = { 0 };
    char output[DISPLAY_NUM_LINES * DISPLAY_LINE_LENGTH] = { 0 };

    for (int i = 0; i < DISPLAY_NUM_LINES; ++i) {
        memcpy(output + (i * DISPLAY_LINE_LENGTH), state->lines[i].characters, DISPLAY_LINE_LENGTH);
    }

    if (memcmp(current_output, output, DISPLAY_NUM_LINES * DISPLAY_LINE_LENGTH) == 0) 
        return;
    memcpy(current_output, output, DISPLAY_NUM_LINES * DISPLAY_LINE_LENGTH);
    display_text(s_fd, current_output, DISPLAY_NUM_LINES * DISPLAY_LINE_LENGTH);
}
