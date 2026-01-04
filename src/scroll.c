/**
 * @file scroll.c
 * @brief text scroll handling
 * @author stefan@gruenzinger.at
 * @author Adrian Helfer
 * @date 04.01.2026
 */

#include <string.h>
#include <stdlib.h>

#include "scroll.h"

display_line_t scroll(scroll_state_t *state, const char* content) {
    display_line_t ret = {0};

    // Reset scroll if content changed
    if (state->content == NULL || strcmp(state->content, content) != 0) {
        state->progress = 0;
        if (state->content != NULL) {
            free(state->content);
        }
        state->content = strdup(content);
    }

    // todo: copy end, pad, copy begin
    // Fits: pad with spaces
    const size_t len = strlen(content);
    const size_t window_len = (state->window_end >= state->window_start) ? 
            (state->window_end - state->window_start) : 0;
    if (len <= window_len) {
        memcpy(ret.characters + state->window_start, content, len);
        for (size_t i = len + state->window_start; i < window_len; i++) {
            ret.characters[i] = ' ';
        }
        return ret;
    }

    // Scroll period includes three separator space
    const size_t period = len + 3;
    for (size_t i = 0; i < window_len; i++) {
        size_t src_pos = (state->progress + i) % period;
        ret.characters[state->window_start + i] = (src_pos < len) ? content[src_pos] : ' ';
    }

    state->progress = (state->progress + 1) % period;
    return ret;
}