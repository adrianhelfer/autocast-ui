/**
 * @file display_term.h
 * @brief terminal display emulation
 * @author stefan@gruenzinger.at
 * @date 02.01.2026
 */

#ifndef DISPLAY_TERM_H_
#define DISPLAY_TERM_H_

#include "display.h"

void display_term_init(void);
void display_term_refresh(const display_state_t* state);

#endif // DISPLAY_TERM_H_
