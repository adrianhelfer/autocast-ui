/**
 * @file display.h
 * @brief common display API
 * @author stefan@gruenzinger.at
 * @author Adrian Helfer
 * @date 02.01.2026
 */

#ifndef DISPLAY_H_
#define DISPLAY_H_

#include <stdint.h>

#define DISPLAY_LINE_LENGTH 14
#define DISPLAY_NUM_LINES 2

#ifndef DISPLAY_USE_TERM 
#define DISPLAY_USE_TERM 0
#endif

#ifndef DISPLAY_USE_SPI
#define DISPLAY_USE_SPI 0
#endif

typedef struct display_line
{
    char characters[DISPLAY_LINE_LENGTH];
} display_line_t;

typedef struct display_state
{
    display_line_t lines[DISPLAY_NUM_LINES];
} display_state_t;

/// initalize the display
void display_init(void);

/// synchronize display with main thread, blocks until display is refreshed
void display_refresh(const display_state_t* state);

#endif // DISPLAY_H_
