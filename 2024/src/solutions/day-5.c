#include <stdio.h>
#include <stdlib.h>
#include "input_utils.h"
// #include "cgmint.h"
#include "common-types.h"
#include "matrix.h"
#include "caoclib.h"

#define SEARCH_SPACE    0
#define SEARCH_CHAR     1

#define INVALID_POS     -1UL

typedef struct {
    size_t number;
    size_t before;
} Rule;

char* GetUpdateSectionStart(char* puzzle_input)
{
    char found_newline = 0;    
    while(*puzzle_input)
    {
        if(found_newline)
        {
            if(*puzzle_input == '\n')
            {
                puzzle_input++;
                break; // Found double newline
            }
            else
                found_newline = 0;
        }
        else
            if(*puzzle_input == '\n')
                found_newline = 1;
        puzzle_input++;
    }
    return puzzle_input;
}

size_t GetRuleCount(char* puzzle_input, char* rule_section_end)
{
    size_t rule_count = 1;

    while(*puzzle_input != '\0' && puzzle_input < rule_section_end)
    {
        if(*puzzle_input == '\n') rule_count++;
        puzzle_input++;
    }

    return rule_count;
}

void ParseRules(Rule* rule_dest, char* src, char* rule_section_end)
{
    // Index into the rule destination table
    size_t idx = 0;

    // Buffer to temporarily store the current number that is being processed
    char num_buf[4];
    size_t buf_idx = 0;

    while(*src != '\0' && src < rule_section_end)
    {
        // If not "special" character just put it into the buffer
        if(*src != '\n' && *src != '|')
        {
            num_buf[buf_idx] = *src;
            buf_idx++;
        }

        if(*src == '|' && buf_idx != 0)
        {
            num_buf[buf_idx] = '\0';                // Null-terminate current buffer contents
            rule_dest[idx].number = atol(num_buf);  // Call atol with the buffer and place in the rule table
            buf_idx = 0;                            // Reset the index of the buffer
        }

        if(*src == '\n' && buf_idx != 0)
        {
            
            num_buf[buf_idx] = '\0';                // Null-terminate current buffer contents
            rule_dest[idx].before = atol(num_buf);  // Call atol with the buffer and place in the rule table
            idx++;                                  // Increment the rule index
            buf_idx = 0;                            // Reset the index of the buffer
        }

        src++;
    }
}

size_t GetRowLength(const char* str, char delim)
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

        if(search_state == SEARCH_CHAR && *str != delim)
        {
            search_state = SEARCH_SPACE;
        }
        else if(search_state == SEARCH_SPACE && *str == delim)
        {
            line_length++;
            search_state = SEARCH_CHAR;
        }
        str++;
    }

    return line_length;
}

size_t GetLongestUpdate(const char* updates)
{
    size_t longest_update = 0;
    const char* cursor = updates;

    while(*cursor)
    {
        // Get the length of the current report
        size_t current_update = GetRowLength(cursor, ',');

        // Compare report size and get largest
        if(current_update > longest_update)
            longest_update = current_update;

        // Move to the first new-line character
        while(*cursor && *cursor != '\n')
            cursor++;

        // Move to the first character past the new-line(s)
        while(*cursor && *cursor == '\n')
            cursor++;
    }

    return longest_update;
}

void ParseUpdates(const char* src, Matrix* matrix)
{
    // Buffer to temporarily store the current number that is being processed
    char num_buf[4];
    u8 buf_idx = 0;

    size_t cur_update_len = 1;
    size_t x = 0;
    size_t y = 0;

    while(*src)
    {
        // If not "special" character just put it into the buffer
        if(*src != '\n' && *src != ',')
        {
            num_buf[buf_idx] = *src;
            buf_idx++;
        }

        if(*src == ',' && buf_idx != 0)
        {
            num_buf[buf_idx] = '\0';                        // Null-terminate current buffer contents
            MatrixSetValue(matrix, x, y, atol(num_buf));    // Call atol with the buffer and place in the matrix
            x++;                                            // Increment the current x value
            cur_update_len++;                               // Increase the size of this report
            buf_idx = 0;                                    // Reset the index of the buffer
        }

        if(*src == '\n' && buf_idx != 0)
        {
            num_buf[buf_idx] = '\0';                        // Null-terminate current buffer contents
            MatrixSetValue(matrix, x, y, atol(num_buf));    // Call atol with the buffer and place in the matrix
            MatrixSetRowLength(matrix, y, cur_update_len);  // Store the update length in the matrix
            cur_update_len = 1;                             // Reset current update length
            y++;                                            // Increment the current y value
            x = 0;                                          // Reset the current x value
            buf_idx = 0;                                    // Reset the index of the buffer
        }

        src++;
    }

    // There might be an extra argument in the buffer waiting to be processed
    if(buf_idx != 0)
    {
        num_buf[buf_idx] = '\0';                        // Null-terminate current buffer contents
        MatrixSetValue(matrix, x, y, atol(num_buf));    // Call atol with the buffer and place in the matrix
        MatrixSetRowLength(matrix, y, cur_update_len);  // Store the update length in the matrix
    }
}

// Returns the index of a value in an array, returns INVALID_POS if not found
size_t GetValueIndex(size_t* arr, size_t arr_len, size_t val)
{
    for(size_t i = 0; i < arr_len; i++)
        if(arr[i] == val) return i;

    return INVALID_POS;
}

void part_one(Matrix* update_matrix, Rule* rule_table, size_t rule_count)
{
    size_t sum = 0;

    for(size_t y = 0; y < update_matrix->length; y++)
    {
        u8 valid = 1;
        size_t update_length = MatrixGetRowLength(update_matrix, y);

        for(size_t x = 0; x < update_length; x++)
        {
            size_t page_number = MatrixGetValue(update_matrix, x, y);

            for(size_t r = 0; r < rule_count; r++)
            {
                const Rule rule = rule_table[r];

                if(rule.number != page_number) continue;

                size_t after_idx = GetValueIndex(MatrixGetRow(update_matrix, y), update_length, rule.before);

                if(after_idx == INVALID_POS) continue;

                if(after_idx > x) continue;

                valid = 0;
                break;
            }

            if(!valid) break;
        }

        if(!valid) continue;

        size_t middle_index = (update_length - 1) / 2;
        sum += MatrixGetValue(update_matrix, middle_index, y);
    }

    printf("The sum of valid updates is: %zu\n", sum);
}

void part_two(Matrix* update_matrix, Rule* rule_table, size_t rule_count)
{
    /*
        Sorting algorythm
        - Start iterating over page numbers
        - If invalid order swap the numbers
        - Iterate from the beginning again
        - Repeat
    */

    size_t sum = 0;

    for(size_t y = 0; y < update_matrix->length; y++)
    {
        u8 order_changed = 0;
        size_t update_length = MatrixGetRowLength(update_matrix, y);

        for(size_t x = 0; x < update_length; x++)
        {
            u8 restart = 0;     // Value to keep track of if we need to restart

            size_t page_number = MatrixGetValue(update_matrix, x, y);

            for(size_t r = 0; r < rule_count; r++)
            {
                // If the number in the rule table is not equal to the current number then the rule does not apply
                if(rule_table[r].number != page_number) continue;

                // Get the index of the value that should be after the current value
                size_t after_idx = GetValueIndex(MatrixGetRow(update_matrix, y), update_length, rule_table[r].before);

                // If the value was not found then it is not part of this update and can be skipped
                if(after_idx == INVALID_POS) continue;

                // If we already have the correct order just keep processing
                if(after_idx > x) continue;

                // Numbers are in the wrong order so swap them and restart
                u8 temp = MatrixGetValue(update_matrix, x, y);
                MatrixSetValue(update_matrix, x, y, MatrixGetValue(update_matrix, after_idx, y));
                MatrixSetValue(update_matrix, after_idx, y, temp);
                order_changed = 1;      // Set order changed flag
                restart = 1;            // Set the restart flag
                break;                  // Return early
            }

            if(restart)
                x = -1UL;   // Set x to -1 as it will be reset to 0 when the next loop iteration starts
        }

        // If the order was not changed then it was corrent from the beginning and should be ignored
        if(!order_changed) continue;

        size_t middle_index = (update_length - 1) / 2;
        sum += MatrixGetValue(update_matrix, middle_index, y);
    }

    printf("The sum of invalid updates is: %zu\n", sum);
}

int main(int argc, char** argv)
{
    AoCLib_Setup(5, argc, argv);

    char* puzzle_input = AoCLib_ReadInput();

    char* update_section_start = GetUpdateSectionStart(puzzle_input);
    char* rule_section_end = update_section_start - 2;

    if(*update_section_start == '\0')
    {
        puts("Did not find update section start");
        exit(EXIT_FAILURE);
    }

    size_t rule_count = GetRuleCount(puzzle_input, rule_section_end);
    Rule* rule_table = malloc(sizeof(Rule) * rule_count);
    ParseRules(rule_table, puzzle_input, rule_section_end);

    size_t update_count = GetLineCount(update_section_start);
    size_t longest_update = GetLongestUpdate(update_section_start);

    Matrix update_data;

    // Initialise the matrix
    MatrixInit(&update_data, update_count, longest_update);

    // Populate matrix
    ParseUpdates(update_section_start, &update_data);

    part_one(&update_data, rule_table, rule_count);
    part_two(&update_data, rule_table, rule_count);

    MatrixFree(&update_data);
    free(puzzle_input);
    free(rule_table);
}