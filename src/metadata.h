/**
 * @file metadata.h
 * @brief metadata storage and parsing
 * @author stefan@gruenzinger.at
 * @author Adrian Helfer
 * @date 03.01.2026
 */

#ifndef METADATA_H_
#define METADATA_H_

void metadata_init(void);
void metadata_parse_line(const char* line);

const char* metadata_title(void);
const char* metadata_artist(void);

bool metadata_playing(void);

#endif // METADATA_H_
