/**
 * @file input.h
 * @brief input pipe handling
 * @author stefan@gruenzinger.at
 * @author Adrian Helfer
 * @date 02.01.2026
 */

#ifndef INPUT_H_
#define INPUT_H_

#define INPUT_MAX_LINE_LENGTH 1024

void input_init(void);

// returns an allocated pointer or NULL
bool input_next_line(char* buf, size_t bufsize);

#endif // INPUT_H_
