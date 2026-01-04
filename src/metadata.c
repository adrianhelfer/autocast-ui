/**
 * @file metadata.c
 * @brief metadata storage and parsing
 * @author stefan@gruenzinger.at
 * @author Adrian Helfer
 * @date 03.01.2026
 */

#include <string.h>
#include <stdio.h>

#include "metadata.h"

#define METADATA_ATTR_LENGTH 512

static const char k_keyTitle[] = "Title: ";
static const char k_keyArtist[] = "Artist: ";
static const char k_keyResume[] = "Resume.";
static const char k_keyPlaySessionEnd[] = "Play Session End.";

static char s_metadata_artist[METADATA_ATTR_LENGTH];
static char s_metadata_title[METADATA_ATTR_LENGTH];

static bool s_metdata_playing;

static void parse_quoted_string(char* buf, size_t bufsize, const char* str)
{
    const char* begin = strchr(str, '"');
    if (begin == NULL) {
        return;
    }

    const char* end = strrchr(str, '"');
    if (end == NULL || end == begin) {
        return;
    }

    size_t len = end - begin - 1;
    if (len > (bufsize - 1)) {
        len = (bufsize - 1);
    }
    memcpy(buf, begin + 1, len);
    buf[len] = '\0';
}

void metadata_init(void)
{
    s_metadata_artist[0] = '\0';
    s_metadata_title[0] = '\0';
    s_metdata_playing = false;
}

void metadata_parse_line(const char* line)
{
    if (strncmp(line, k_keyTitle, sizeof(k_keyTitle) - 1) == 0) {
        line += sizeof(k_keyTitle) - 1;
        parse_quoted_string(s_metadata_title, sizeof(s_metadata_title), line);
        fprintf(stderr, ">> got title: %s\n", s_metadata_title);
    }
    if (strncmp(line, k_keyArtist, sizeof(k_keyArtist) - 1) == 0) {
        line += sizeof(k_keyArtist) - 1;
        parse_quoted_string(s_metadata_artist, sizeof(s_metadata_artist), line);
        fprintf(stderr, ">> got artist: %s\n", s_metadata_artist);
    }
    if (strncmp(line, k_keyResume, sizeof(k_keyResume) - 1) == 0) {
        s_metdata_playing = true;
    }
    if (strncmp(line, k_keyPlaySessionEnd, sizeof(k_keyPlaySessionEnd) - 1) == 0) {
        s_metdata_playing = false;
    }
}

const char* metadata_title(void)
{
    return s_metadata_title;
}

const char* metadata_artist(void)
{
    return s_metadata_artist;
}

bool metadata_playing(void)
{
    return s_metdata_playing;
}