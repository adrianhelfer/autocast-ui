/**
 * @file input.c
 * @brief input pipe handling
 * @author stefan@gruenzinger.at
 * @author Adrian Helfer
 * @date 02.01.2026
 */

#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/types.h>
#include <linux/spi/spidev.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>
#include <poll.h>
#include <errno.h>

#include "input.h"

static_assert((INPUT_MAX_LINE_LENGTH & (INPUT_MAX_LINE_LENGTH - 1)) == 0);

static bool s_stdin_open;

static char s_buffer[INPUT_MAX_LINE_LENGTH];
static int s_buffer_write_count;
static int s_buffer_read_count;
static int s_buffer_line_begin_count;

static void copy_from_buffer(char* buf, size_t count, int start_idx)
{
    size_t count_to_end = INPUT_MAX_LINE_LENGTH - start_idx;
    int tail_count = (count < count_to_end) ? count : count_to_end;

    memcpy(buf, s_buffer + start_idx, tail_count);
    count -= tail_count;
    buf += tail_count;

    if (count > 0) {
        memcpy(buf, s_buffer, count);
    }
}

static bool handle_newline(char* buf, size_t bufsize)
{
    size_t line_len = s_buffer_read_count - s_buffer_line_begin_count;
    if (line_len < INPUT_MAX_LINE_LENGTH) {
        size_t copy_count = ((bufsize - 1) < line_len) ? (bufsize - 1) : line_len;
        copy_from_buffer(buf, copy_count, 
                s_buffer_line_begin_count & (INPUT_MAX_LINE_LENGTH - 1));
        buf[copy_count] = '\0';
        return true;
    }
    return false;
}

static bool read_from_stdin()
{
    if (!s_stdin_open) {
        return true;
    }

    struct pollfd pfd;
    pfd.fd = STDIN_FILENO;
    pfd.events = POLLIN;

    int pr = poll(&pfd, 1, 0);
    if (pr < 0) {
        perror("poll");
        return false;
    }

    if (pr > 0) {
        // POLLHUP does not mean we read all the data from the stream yet, just that the 
        // stream was closed!
        if (pfd.revents & (/*POLLHUP |*/ POLLERR | POLLNVAL)) {
            s_stdin_open = false;
        }
        if (pfd.revents & (POLLIN)) {
            int write_idx = s_buffer_write_count & (INPUT_MAX_LINE_LENGTH - 1);

            int free_count = INPUT_MAX_LINE_LENGTH - (s_buffer_write_count - s_buffer_read_count);

            int count_to_end = INPUT_MAX_LINE_LENGTH - write_idx;
            int read_count = (count_to_end < free_count) ? count_to_end : free_count;

            ssize_t t_read = read(STDIN_FILENO, s_buffer + write_idx, read_count);
            if (t_read == 0 && read_count != 0) {
                s_stdin_open = false;
            }

            if (t_read < 0) {
                perror("read");
                t_read = 0;
            }
            s_buffer_write_count += t_read;
        }
    }

    return true;
}

void input_init(void)
{
    s_stdin_open = true;
    memset(s_buffer, 0, INPUT_MAX_LINE_LENGTH);
    s_buffer_write_count = 0;
    s_buffer_read_count = 0;
    s_buffer_line_begin_count = 0;
}

bool input_next_line(char* buf, size_t bufsize)
{
    if (!read_from_stdin()) {
        return false;
    }

    bool valid_line = false;
    while (!valid_line && s_buffer_read_count != s_buffer_write_count) {
        int read_idx = s_buffer_read_count & (INPUT_MAX_LINE_LENGTH - 1);
        if (s_buffer[read_idx] == '\n') {
            valid_line = handle_newline(buf, bufsize);
            s_buffer_line_begin_count = s_buffer_read_count + 1;
        }
        s_buffer_read_count++;
    }

    // handle end of file
    if (!s_stdin_open && s_buffer_read_count == s_buffer_write_count && 
            s_buffer_line_begin_count != (s_buffer_read_count + 1)) {
        valid_line = handle_newline(buf, bufsize);
        s_buffer_line_begin_count = s_buffer_read_count + 1;
    } 

    return valid_line;
}