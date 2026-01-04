/**
 * @file display_spi.h
 * @brief segment display connected via SPI
 * @author stefan@gruenzinger.at
 * @author Adrian Helfer
 * @date 02.01.2026
 */

#ifndef DISPLAY_SPI_H_
#define DISPLAY_SPI_H_

#include "display.h"

void display_spi_init(void);
void display_spi_refresh(const display_state_t* state);

#endif // DISPLAY_SPI_H_
