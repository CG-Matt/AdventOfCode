#include <common.h>
#include <ctype.h>
#include <string.h>
#include <cgmint.h>

/**
 * Advances `c` until the next instance of 'd' or 'm'
 * @param c The data pointer to advance.
 * @return The advanced data pointer.
 */
inline char* skip_until_next(char* c)
{
    while(*c != 'd' && *c != 'm')
        c++;

    return c;
}

char* search_do(char* data, u8* success)
{
    *success = 0;

    // If the sequence does not begin with an 'd' we can return immediately
    if(*data != 'd') return data;
    data++;

    if(*data != 'o') return data;
    data++;

    if(*data != '(')
    {
        data -= 2; // This is done because the start "do" could be part of the do() sequence
        return data;
    }
    data++;

    if(*data != ')') return data;
    data++;

    *success = 1;

    return data;
}

char* search_dont(char* data, u8* success)
{
    *success = 0;

    // If the sequence does not begin with an 'd' we can return immediately
    if(*data != 'd') return data;
    data++;

    if(*data != 'o') return data;
    data++;

    if(*data != 'n')
    {
        data -= 2; // This is done because the start "do" could be part of the do() sequence
        return data;
    }
    data++;

    if(*data != '\'') return data;
    data++;

    if(*data != 't') return data;
    data++;

    if(*data != '(') return data;
    data++;

    if(*data != ')') return data;
    data++;

    *success = 1;

    return data;
}

char* search_mul(char* data, size_t* result_dest)
{
    // Declare local variables
    size_t num_buf_idx = 0;
    char num_buf[4];
    size_t num1;
    size_t num2;

    // If we return early, result will be set to 0,
    // This way we can add the result every time,
    // Even if the search failed.
    *result_dest = 0;

    if(*data != 'm') return data;
    data++;

    if(*data != 'u') return data;
    data++;

    if(*data != 'l') return data;
    data++;

    if(*data != '(') return data;
    data++;

    while(isdigit(*data))
    {
        if(num_buf_idx == 3) break;
        num_buf[num_buf_idx] = *data;
        num_buf_idx++;
        data++;
    }

    num_buf[num_buf_idx] = '\0';
    num1 = atoi(num_buf);
    num_buf_idx = 0;

    if(*data != ',') return data;
    data++;

    while(isdigit(*data))
    {
        if(num_buf_idx == 3) break;
        num_buf[num_buf_idx] = *data;
        num_buf_idx++;
        data++;
    }

    num_buf[num_buf_idx] = '\0';
    num2 = atoi(num_buf);
    num_buf_idx = 0;

    if(*data != ')') return data;
    data++;

    *result_dest = num1 * num2;

    return data;
}

void part_one(char* puzzle_input)
{
    size_t sum = 0;
    size_t result = 0;

    while(*puzzle_input)
    {
        // Skip until the next 'm' character
        while(*puzzle_input != 'm') puzzle_input++;

        // Search for a valid mul operation
        puzzle_input = search_mul(puzzle_input, &result);

        // Add the resulting number to the sum
        sum += result;
    }

    printf("The total is: %zu\n", sum);
}

void part_two(char* puzzle_input)
{
    size_t sum = 0;
    size_t result = 0;
    u8 skip = 0;
    u8 success = 0;

    while(*puzzle_input)
    {
        puzzle_input = skip_until_next(puzzle_input);

        puzzle_input = search_do(puzzle_input, &success);
        if(success) skip = 0;

        puzzle_input = search_dont(puzzle_input, &success);
        if(success) skip = 1;

        if(!skip)
        {
            puzzle_input = search_mul(puzzle_input, &result);
            // 0 is returned if search fail so it's ok to still add it.
            sum += result;
        }
        else
        {
            // This must be done otherwise we will get stuck on the letter 'm'
            // When we should skip it
            puzzle_input++;
        }
    }

    printf("The total is: %zu\n", sum);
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

    part_one(puzzle_input);
    part_two(puzzle_input);

    free(puzzle_input);
}