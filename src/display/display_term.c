/**
 * @file display_term.c
 * @brief terminal display emulation
 * @author stefan@gruenzinger.at
 * @date 02.01.2026
 */

#include <memory.h>
#include <stdio.h>

#include "display_term.h"

#define STR(s) #s
#define XSTR(s) STR(s)


void display_term_init(void)
{
    printf("\033[2J"); // erase screen
    printf("\033[1;1H"); // move cursor to origin
    printf("\n");
    printf("\n");
    printf("------------------------------------------------------------------\n");
}

void display_term_refresh(const display_state_t* state)
{
    printf("\0337"); // save cursor position
    printf("\033[1;1H"); // move cursor to origin
    for (int i = 0; i < DISPLAY_NUM_LINES; ++i) {
        printf("\033[2K"); // erase line
        // printf("%.*s\n", DISPLAY_LINE_LENGTH, state->lines[i].characters);
        for (int j = 0; j < DISPLAY_LINE_LENGTH; ++j) {
            char c = state->lines[i].characters[j];
            if (c < 32 || c >= 0x7F) {
                c = '.';
            }
            printf("|%c", c);
        }
        printf("|\n");
    }
    printf("------------------------------------------------------------------\n");
    printf("\0338"); // restore cursor position
    fflush(stdout);
}
