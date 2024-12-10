#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <input_utils.h>
#include <cgmint.h>

#define SEARCH_SPACE    0
#define SEARCH_CHAR     1

#define UNSAFE          0
#define SAFE            1

#define MODE_INVALID    0
#define MODE_DESCENDING 1
#define MODE_ASCENDING  2

size_t get_line_length(const char* str)
{
    // There should always be at least 1 token
    size_t line_length = 1;

    // Skip over whitespace at the beginning if any
    while(*str == ' ')
        str++;

    u8 search_state = SEARCH_CHAR;

    while(*str)
    {
        // Stop searching if we are at a new-line character
        if(*str == '\n') break;

        if(search_state == SEARCH_CHAR && *str != ' ')
        {
            search_state = SEARCH_SPACE;
        }
        else if(search_state == SEARCH_SPACE && *str == ' ')
        {
            line_length++;
            search_state = SEARCH_CHAR;
        }
        str++;
    }

    return line_length;
}

size_t get_longest_report(const char* report_data)
{
    size_t longest_report = 0;
    const char* cursor = report_data;

    while(*cursor)
    {
        // Get the length of the current report
        size_t current_report = get_line_length(cursor);

        // Compare report size and get largest
        if(current_report > longest_report)
            longest_report = current_report;

        // Move to the first new-line character
        while(*cursor && *cursor != '\n')
            cursor++;

        // Move to the first character past the new-line(s)
        while(*cursor && *cursor == '\n')
            cursor++;
    }

    return longest_report;
}

void FillMatrix(const char* src, size_t* matrix_dest, size_t matrix_width)
{
    // Buffer to temporarily store the current number that is being processed
    char num_buf[10];
    size_t buf_idx = 0;

    size_t current_report_length = 1;
    size_t x = 1;
    size_t y = 0;

    while(*src)
    {
        // If not "special" character just put it into the buffer
        if(*src != '\n' && *src != ' ')
        {
            num_buf[buf_idx] = *src;
            buf_idx++;
        }

        if(*src == ' ' && buf_idx != 0)
        {
            // Null-terminate current buffer contents
            num_buf[buf_idx] = '\0';
            // Call atol with the buffer and place in the correct place in the matrix
            matrix_dest[y * matrix_width + x] = atol(num_buf);

            // Increment the current x value
            x++;
            // Increase the size of this report
            current_report_length++;
            // Reset the index of the buffer
            buf_idx = 0;
        }

        if(*src == '\n' && buf_idx != 0)
        {
            // Null-terminate current buffer contents
            num_buf[buf_idx] = '\0';
            // Call atol with the buffer and place in the correct place in the matrix
            matrix_dest[y * matrix_width + x] = atol(num_buf);

            // Store the report length in the matrix and reset it
            matrix_dest[y * matrix_width] = current_report_length;
            current_report_length = 1;
            // Increment the current y value
            y++;
            // Reset the current x value
            x = 1;
            // Reset the index of the buffer
            buf_idx = 0;
        }

        src++;
    }

    // There might be an extra argument in the buffer waiting to be processed
    if(buf_idx != 0)
    {
        // Null-terminate current buffer contents
        num_buf[buf_idx] = '\0';
        // Call atol with the buffer and place in the correct place in the matrix
        matrix_dest[y * matrix_width + x] = atol(num_buf);
        // Store the report length in the matrix
        matrix_dest[y * matrix_width] = current_report_length;
    }
}

/**
 * Checks what mode a report starts with and sets all approperiate values
 * @param point_1 The first data point (current) to check.
 * @param point_2 The second data point (next) to check.
 * @return The mode that the report starts with.
 */
char check_mode(size_t point_1, size_t point_2)
{
    int diff = point_2 - point_1;

    if(abs(diff) > 3)
        return MODE_INVALID;
    if(diff > 0)
        return MODE_ASCENDING;
    if(diff < 0)
        return MODE_DESCENDING;

    // diff == 0
    return MODE_INVALID;
}

/**
 * Checks if the jump between two numbers in a report is safe.
 * It will also set all approperiate flags accordingly.
 * @param point_1 The first data point (current) to check.
 * @param point_2 The second data point (next) to check.
 * @param mode The mode in which we are traversing the report.
 * @return ```SAFE``` if the jump is safe, ```UNSAFE``` otherwise.
 */
char check_safe(size_t point_1, size_t point_2, char mode)
{
    int diff = point_2 - point_1;

    if(diff == 0)
        return UNSAFE;
    if(abs(diff) > 3)
        return UNSAFE;
    if(diff < 0 && mode == MODE_ASCENDING)
        return UNSAFE;
    if(diff > 0 && mode == MODE_DESCENDING)
        return UNSAFE;

    return SAFE;
}

void part_one(size_t* data_matrix, size_t length, size_t width)
{
    size_t safe_count = 0;

    // Loop over reports and check if safe
    for(size_t y = 0; y < length; y++)
    {
        char is_safe = SAFE;

        // We will assume that the report will always have a length of at least 2
        char mode = check_mode(data_matrix[y * width + 1], data_matrix[y * width + 2]);

        // If an invalid mode has been returned we should count the report as unsafe
        if(!mode) continue;

        // We remove 1 from the length as we want to stop before the last value
        // We remove another 1 as the first value was already checked
        for(size_t x = 0; x < data_matrix[y * width] - 2; x++)
        {
            is_safe = check_safe(data_matrix[y * width + x + 2], data_matrix[y * width + x + 3], mode);
                
            if(!is_safe)
                break;
        }

        if(is_safe) safe_count++;
    }

    printf("Total safe values: %zu\n", safe_count);
}

void part_two(size_t* data_matrix, size_t length, size_t width)
{
    size_t safe_count = 0;

    // This will be larger than needed but it is for safety
    size_t current_report[width - 1 - 1];

    // Loop over reports and check if safe
    for(size_t y = 0; y < length; y++)
    {
        // Loop over the report removing one value at a time and check if safe
        // If we find at least one safe solution we can conclude the report is safe
        for(size_t i = 0; i < data_matrix[y * width]; i++)
        {
            size_t copy_offset = 0;
            
            // Transfer values from the report - 1 value to a new array
            for(size_t j = 0; j < data_matrix[y * width]; j++)
            {
                if(j != i)
                    current_report[copy_offset] = data_matrix[y * width + j + 1];
                else
                    copy_offset--;

                copy_offset++;
            }

            char is_safe = SAFE;

            // We will assume that the report will always have a length of at least 2
            char mode = check_mode(current_report[0], current_report[1]);

            // If an invalid mode has been returned we continue to the next combination
            if(!mode) continue;

            // We remove 1 from the length as we want to stop before the last value
            // We remove another 1 as the first value was already checked
            // We remove another 1 as the list is now 1 shorter
            for(size_t x = 0; x < data_matrix[y * width] - 3; x++)
            {
                is_safe = check_safe(current_report[x+1], current_report[x+2], mode);
                
                // If jump is unsafe no reason to continue checking rest of sequence
                if(!is_safe)
                    break;
            }

            // If not safe check other permutations
            if(!is_safe) continue;
            else
            {
                // If safe increment safe counter and move to the next report
                safe_count++;
                break;
            }
        }
    }
    printf("Total safe values: %zu\n", safe_count);
}

int main(int argc, char** argv)
{
    if(argc < 2)
    {
        puts("Please provide a file name to execute.");
        exit(EXIT_FAILURE);
    }

    char* puzzle_input = ReadFile(argv[1]);

    if(!puzzle_input)
    {
        puts("Unable to open input file for reading.");
        exit(EXIT_FAILURE);
    }

    size_t report_count = GetLineCount(puzzle_input);
    size_t report_length = get_longest_report(puzzle_input);

    printf("There are: %zu reports, with a maximum length of: %zu\n", report_count, report_length);

    // The structure of the matrix will be as follows
    // [size_of_report, data...],
    // ...

    // Add 1 to the width to store the array length at the beginning
    size_t width = report_length + 1;

    size_t* data_matrix = malloc(sizeof(size_t) * width * report_count);

    FillMatrix(puzzle_input, data_matrix, width);

    part_one(data_matrix, report_count, width);
    part_two(data_matrix, report_count, width);

    free(data_matrix);
    free(puzzle_input);
}