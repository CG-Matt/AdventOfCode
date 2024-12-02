#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

#define NOT_VISITED 0
#define VISITED     1

size_t find_smallest_unvisited(const size_t* list, unsigned char* visit_list, size_t size)
{
    size_t smallest_value = -1UL;
    size_t smallest_index = 0;

    // Loop over all values and find the smallest one
    for(size_t i = 0; i < size; i++)
    {
        // Skip the values if visited
        if(visit_list[i] == VISITED) continue;

        // Check if the value at that index is smaller and 
        if(list[i] < smallest_value)
        {
            smallest_index = i;
            smallest_value = list[i];
        }
    }

    // Mark value as visited and return
    visit_list[smallest_index] = VISITED;
    return list[smallest_index];
}

size_t get_num_pairs(const char* puzzle_input)
{
    // There should always be at least one pair
    size_t number_of_pairs = 1;

    // Loop over input until null terminator
    while(*puzzle_input)
    {
        if(*puzzle_input == '\n') number_of_pairs++;
        puzzle_input++;
    }

    return number_of_pairs;
}

void parse_pairs(const char* puzzle_input, size_t* list_one_dest, size_t* list_two_dest, size_t* list_size_dest)
{
    // Buffer to temporarily store the current number that is being processed
    char num_buf[10];
    size_t buf_idx = 0;

    char* buf_cursor = num_buf;

    size_t list_one_idx = 0;
    size_t list_two_idx = 0;

    while(*puzzle_input)
    {
        // If not "special" character just put it into the buffer
        if(*puzzle_input != '\n' && *puzzle_input != ' ')
        {
            num_buf[buf_idx] = *puzzle_input;
            buf_idx++;
        }

        if(*puzzle_input == ' ' && buf_idx != 0)
        {
            num_buf[buf_idx + 1] = '\0';
            list_one_dest[list_one_idx] = atol(num_buf);

            list_one_idx++;
            buf_idx = 0;
        }

        if(*puzzle_input == '\n' && buf_idx != 0)
        {
            num_buf[buf_idx + 1] = '\0';
            list_two_dest[list_two_idx] = atol(num_buf);

            list_two_idx++;
            buf_idx = 0;
        }

        puzzle_input++;
    }

    // There might be an extra argument in the buffer waiting to be processed
    if(buf_idx != 0)
    {
        num_buf[buf_idx + 1] = '\0';
        list_two_dest[list_two_idx] = atol(num_buf);
        list_two_idx++;
    }

    if(list_one_idx != list_two_idx)
    {
        printf("The index of the two lists does not match %zu : %zu\n", list_one_idx, list_two_idx);
        exit(EXIT_FAILURE);
    }

    *list_size_dest = list_one_idx;
}

void part_one(size_t* list_one, size_t* list_two, size_t list_size, size_t num_pairs)
{
    // Malloc arrays to store which numbers in the lists have been visited
    unsigned char* list_one_visited = calloc(num_pairs, sizeof(unsigned char));
    unsigned char* list_two_visited = calloc(num_pairs, sizeof(unsigned char));

    size_t sum = 0;

    for(size_t i = 0; i < list_size; i++)
    {
        size_t val_one = find_smallest_unvisited(list_one, list_one_visited, list_size);
        size_t val_two = find_smallest_unvisited(list_two, list_two_visited, list_size);

        // We only care about the difference so we take the absolute value
        sum += abs(val_one - val_two);
    }

    printf("The sum of differences is: %zu\n", sum);

    // Free resources
    free(list_one_visited);
    free(list_two_visited);
}

void part_two(const size_t* list_one, const size_t* list_two, size_t list_size)
{
    size_t similarity_score = 0;

    for(size_t i = 0; i < list_size; i++)
    {
        size_t search_val = list_one[i];
        size_t find_count = 0;

        // Loop over the second array to find the numer of times that number appears
        for(size_t j = 0; j < list_size; j++)
        {
            if(list_two[j] == search_val) find_count++;
        }

        // Add the respective value to the similarity score
        similarity_score += search_val * find_count;
    }

    printf("The similarity score is: %zu\n", similarity_score);
}

int main(int argc, char** argv)
{
    if(argc < 2)
    {
        puts("Please provide a file name to execute.");
        exit(EXIT_FAILURE);
    }

    struct stat file_info;

    FILE* in_file = fopen(argv[1], "r");
    
    if(!in_file)
    {
        puts("Unable to open input file for reading.");
        exit(EXIT_FAILURE);
    }

    stat(argv[1], &file_info);

    // The input file should be a text file with no null bytes, ie. a string.
    // Therefore it should be ok to add 1 to the size and null terminate it.
    char* file_contents = malloc(file_info.st_size + 1);
    fread(file_contents, 1, file_info.st_size, in_file);
    file_contents[file_info.st_size] = '\0';
    fclose(in_file);

    // Get the number of pairs in the input file
    size_t number_of_pairs = get_num_pairs(file_contents);

    // Malloc arrays to store the numbers
    size_t* list_one = malloc(sizeof(size_t) * number_of_pairs);
    size_t* list_two = malloc(sizeof(size_t) * number_of_pairs);
    size_t list_size;

    parse_pairs(file_contents, list_one, list_two, &list_size);

    // File contents are no longer needed so will be freed
    free(file_contents);

    part_one(list_one, list_two, list_size, number_of_pairs);    
    part_two(list_one, list_two, list_size);

    // Free all resources
    free(list_one);
    free(list_two);
}