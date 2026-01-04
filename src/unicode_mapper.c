/**
 * @file unicode_mapper.h
 * @brief unicode mapping and fixing
 * @author stefan@gruenzinger.at
 * @date 03.01.2026
 */

#include <string.h>
#include <stdio.h>

#include "grapheme.h"

#include "unicode_mapper.h"

typedef struct replacement
{
    uint_least32_t begin_cp;
    uint_least32_t end_cp;
    char replacement0;
    char replacement1;
} replacement_t;

const replacement_t replacement_table[] = {
    { 0x00C0, 0x00C6, 'A', 0 },
    { 0x00C7, 0x00C7, 'C', 0 },
    { 0x00C8, 0x00CB, 'E', 0 },
    { 0x00CC, 0x00CF, 'I', 0 },
    { 0x00D1, 0x00D1, 'N', 0 },
    { 0x00D2, 0x00D6, 'O', 0 },
    { 0x00D8, 0x00D8, 'O', 0 },
    { 0x00D9, 0x00DC, 'U', 0 },
    { 0x00DD, 0x00DD, 'Y', 0 },

    { 0x00DF, 0x00DF, 's', 'z' },
    { 0x00E0, 0x00E6, 'a', 0 },
    { 0x00E7, 0x00E7, 'c', 0 },
    { 0x00E8, 0x00EB, 'e', 0 },
    { 0x00EC, 0x00EF, 'i', 0 },
    { 0x00F1, 0x00F1, 'n', 0 },
    { 0x00F2, 0x00F6, 'o', 0 },
    { 0x00F8, 0x00F8, 'o', 0 },
    { 0x00F9, 0x00FC, 'u', 0 },
    { 0x00FD, 0x00FD, 't', 0 },

    { 0x1E9E, 0x1E9E, 'S', 'Z' },

    // replace everything unknow with a special character
    // this character has to be handled correctly by the display driver
    { 0x0100, 0xFFFF'FFFF, '\1', 0 },
};

void mapper_fix(char* str)
{
    size_t remaining_len = strlen(str);
    while (*str) {
        uint_least32_t cp;
        size_t skip = grapheme_decode_utf8(str, SIZE_MAX, &cp);

        for (size_t i = 0; i < (sizeof(replacement_table) / sizeof(*replacement_table)); ++i) {
            replacement_t repl = replacement_table[i];
            if (cp >= repl.begin_cp && cp <= repl.end_cp) {
                size_t repl_len = (repl.replacement1 > 0) ? 2 : 1;
                memmove(str + repl_len, str + skip, remaining_len - skip + 1);
                *str = repl.replacement0;
                if (repl.replacement1 > 0) {
                    *(str + 1) = repl.replacement1;
                }
                skip = repl_len;
                break;
            }
        }

        str += skip;
        remaining_len -= skip;
    }
}