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

#include "display/display.h"
#include "input.h"
#include "metadata.h"
#include "unicode_mapper.h"
#include "filter.h"
#include "scroll.h"

static uint64_t millis(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1'000ULL + (uint64_t)ts.tv_nsec / 1'000'000ULL;
}

int main(void) 
{
    scroll_state_t title_scroll  = {0};
    scroll_state_t artist_scroll = {0};

    title_scroll.window_start = 1;
    title_scroll.window_end = DISPLAY_LINE_LENGTH;
    artist_scroll.window_start = 0;
    artist_scroll.window_end = DISPLAY_LINE_LENGTH;

    const uint64_t interval_ms = 150;
    
    uint64_t nextTS = millis();

    display_init();
    input_init();

    char line[INPUT_MAX_LINE_LENGTH];
    display_state_t state = {};

    memset(&state.lines[1].characters, ' ', DISPLAY_LINE_LENGTH);

    for (;;) {
        if (input_next_line(line, sizeof(line))) {
            fprintf(stderr, "got line: '%s'\n", line);
            metadata_parse_line(line);
        }

        uint64_t nowTS = millis();
        while (nowTS > nextTS) {
            nextTS += interval_ms;

            char* title = strdup(metadata_title());
            mapper_fix(title);
            filter_video_available(title);
            trim_end(title);
            
            char* artist = strdup(metadata_artist());
            mapper_fix(artist);
            filter_video_available(artist);
            trim_end(artist);

            title_scroll.window_start = metadata_playing() ? 0 : 1;

            state.lines[0] = scroll(&title_scroll, title);
            if(!metadata_playing()) {
                state.lines[0].characters[0] = '#';
            }
            state.lines[1] = scroll(&artist_scroll, artist);
            display_refresh(&state);

            free(title);
            free(artist);

            nowTS = millis();
        }

        int64_t delta = nextTS - nowTS;
        if (delta > 0) {
            usleep((delta / 10) * 1000);
        }
    }

    return 0;
}