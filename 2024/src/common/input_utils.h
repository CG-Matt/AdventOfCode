#pragma once

#include <stddef.h>

/**
 * Gets the number of lines in a null-terminated string.
 * i.e the number of new-line characters + 1.
 * @param str Null-terminated string to check.
 * @return The count of lines
 */
size_t GetLineCount(const char* str)
{
    // There will always be at least 1 line
    size_t line_count = 1;

    // Loop over input until null terminator
    while(*str)
    {
        if(*str == '\n') line_count++;
        str++;
    }

    return line_count;
}
