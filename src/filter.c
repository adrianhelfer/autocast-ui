/**
 * @file filter.h
 * @brief string filter
 * @author stefan@gruenzinger.at
 * @date 03.01.2026
 */

#include <string.h>
#include <ctype.h>

#include "filter.h"

static char* strrcasestr(const char* haystack, const char* needle)
{
    if (*needle == '\0') {
        return (char*)haystack;
    }

    char* result = NULL;
    while(true) {
        char* p = strcasestr(haystack, needle);
        if (p == NULL) {
            break;
        }
        result = p;
        haystack = p + 1;
    }

    return result;
}

void filter_video_available(char* str)
{
    char* begin = strrcasestr(str, "video available");
    if (begin != NULL) {
        *(begin - 2) = '\0'; // todo: fix
    }
}

void trim_end(char* str)
{
    for(char* end = str + strlen(str) - 1; end != str && isspace(*end); --end) {
        *end = '\0';
    }
}

void filter(char* str)
{
    filter_video_available(str);
    trim_end(str);
}