#include <common.h>

int check_bounds(size_t coord, size_t max, int dir)
{
    // If number underflows it will be greater than max
    return coord + (3 * dir) < max;
}

int check_bounds_box(size_t x, size_t y, size_t x_max, size_t y_max)
{
    if(x + 1 >= x_max) return 0;
    if(x - 1 >= x_max) return 0;
    if(y + 1 >= y_max) return 0;
    if(y - 1 >= y_max) return 0;
    return 1;
}

size_t get_grid_width(char* data)
{
    char* start = data;
    while(*data && *data != '\n')
        data++;

    return data - start;
}

/**
 * Transfers values from `data` into `matrix` while skipping '\n' characters
 */
void fill_matrix(char* matrix, char* data)
{
    size_t matrix_idx = 0;

    while(*data)
    {
        if(*data != '\n')
        {
            matrix[matrix_idx] = *data;
            matrix_idx++;
        }
        data++;
    }
}

int check_XMAS(char* matrix, size_t width, size_t x, size_t y, int x_dir, int y_dir)
{
    if(matrix[(y + (1 * y_dir)) * width + (x + (1 * x_dir))] != 'M') return 0;
    if(matrix[(y + (2 * y_dir)) * width + (x + (2 * x_dir))] != 'A') return 0;
    if(matrix[(y + (3 * y_dir)) * width + (x + (3 * x_dir))] != 'S') return 0;
    return 1;
}

int check_X_MAS(char* matrix, size_t width, size_t x, size_t y)
{
    char NW = matrix[(y - 1) * width + (x - 1)];
    char NE = matrix[(y - 1) * width + (x + 1)];
    char SW = matrix[(y + 1) * width + (x - 1)];
    char SE = matrix[(y + 1) * width + (x + 1)];

    /**
     * M.M
     * .A.
     * S.S
     */
    if(NW == 'M' && NE == 'M' && SW == 'S' && SE == 'S') return 1;

    /**
     * S.M
     * .A.
     * S.M
     */
    if(NW == 'S' && NE == 'M' && SW == 'S' && SE == 'M') return 1;

    /**
     * S.S
     * .A.
     * M.M
     */
    if(NW == 'S' && NE == 'S' && SW == 'M' && SE == 'M') return 1;

    /**
     * M.S
     * .A.
     * M.S
     */
    if(NW == 'M' && NE == 'S' && SW == 'M' && SE == 'S') return 1;

    return 0;
}

void part_one(char* matrix, size_t width, size_t length)
{
    // Iterate over entire matrix searching for the character 'X'
    size_t count = 0;

    for(size_t y = 0; y < length; y++)
    {
        for(size_t x = 0; x < width; x++)
        {
            char c = matrix[y * length + x];

            if(c != 'X') continue;

            // Check for every possible direction
            for(int y_dir = -1; y_dir < 2; y_dir++)
            {
                for(int x_dir = -1; x_dir < 2; x_dir++)
                {
                    if(check_bounds(y, length, y_dir) && check_bounds(x, width, x_dir))
                    {
                        count += check_XMAS(matrix, width, x, y, x_dir, y_dir);
                        // printf("[%zu,%zu] -> {%d,%d}\n", x, y, x_dir, y_dir)
                    }
                }
            }
        }
    }

    printf("XMAS count: %zu\n", count);
}

void part_two(char* matrix, size_t width, size_t length)
{
    // Iterate over entire matrix searching for the character 'A'
    size_t count = 0;

    for(size_t y = 0; y < length; y++)
    {
        for(size_t x = 0; x < width; x++)
        {
            char c = matrix[y * length + x];

            if(c != 'A') continue;

            // Check for every possible direction
            // for(int y_dir = -1; y_dir < 2; y_dir++)
            // {
                // for(int x_dir = -1; x_dir < 2; x_dir++)
                // {
                // }
            // }

            
            if(check_bounds_box(x, y, width, length))
            {
                count += check_X_MAS(matrix, width, x, y);
            }
        }
    }

    printf("X-MAS count: %zu\n", count);
}

int main(int argc, char** argv)
{
    char* puzzle_input = GetInput(argc, argv);

    size_t width = get_grid_width(puzzle_input);
    size_t length = GetLineCount(puzzle_input);

    char* matrix = malloc(sizeof(char) * width * length);

    fill_matrix(matrix, puzzle_input);

    free(puzzle_input);

    part_one(matrix, width, length);
    part_two(matrix, width, length);

    free(matrix);
}