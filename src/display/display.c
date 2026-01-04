/**
 * @file display.c
 * @brief common display API
 * @author stefan@gruenzinger.at
 * @author Adrian Helfer
 * @date 02.01.2026
 */

#include <stdio.h>
#include <string.h>

#include "display.h"

#if (DISPLAY_USE_TERM != 0)
#include "display_term.h"
#endif

#if (DISPLAY_USE_SPI != 0)
#include "display_spi.h"
#endif

void display_init(void)
{
#if (DISPLAY_USE_TERM != 0)
    display_term_init();
#endif

#if (DISPLAY_USE_SPI != 0)
    display_spi_init();
#endif
}

void display_refresh(const display_state_t* state)
{
#if (DISPLAY_USE_TERM != 0)
    display_term_refresh(state);
#endif

#if (DISPLAY_USE_SPI != 0)
    display_spi_refresh(state);
#endif
}