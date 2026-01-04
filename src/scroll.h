/**
 * @file scroll.h
 * @brief text scroll handling
 * @author stefan@gruenzinger.at
 * @author Adrian Helfer
 * @date 04.01.2026
 */

#ifndef SCROLL_H_
#define SCROLL_H_

#include <stddef.h>

#include "display/display.h"

typedef struct scroll_state {
    size_t progress;
    size_t window_start;
    size_t window_end;
    char* content;
} scroll_state_t;

display_line_t scroll(scroll_state_t* state, const char* content);

#endif // SCROLL_H_
