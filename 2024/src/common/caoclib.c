#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "caoclib.h"

// Global state variables
static const char* _aoclib_executable_path = NULL;
static int _aoclib_day = 0;
static char _aoclib_input_path[256] = {0};

void AoCLib_Setup(int day, int argc, char** argv)
{
    _aoclib_executable_path = argv[0];

    _aoclib_day = day;

    snprintf(_aoclib_input_path, sizeof(_aoclib_input_path), "input/day-%i.txt", day);

    for(int i = 1; i < argc; i++)
    {
        const char* argument = argv[i];

        if(strcmp(argument, "-i") == 0 || strcmp(argument, "--input") == 0)
        {
            if(i == argc - 1)
            {
                printf("Too few arguments, expected <file-path> after %s.\n", argument);
                AoCLib_PrintUsage();
                exit(EXIT_FAILURE);
            }

            strncpy(_aoclib_input_path, argv[++i], sizeof(_aoclib_input_path));
        }
        else if(strcmp(argument, "--help") == 0)
        {
            AoCLib_PrintUsage();
            exit(EXIT_SUCCESS);
        }
        else
        {
            printf("Unknown argument: %s.\n", argument);
            AoCLib_PrintUsage();
            exit(EXIT_FAILURE);
        }
    }
}

void AoCLib_PrintUsage(void)
{
    printf("Usage: %s [options]\n", _aoclib_executable_path);
    printf("Options:\n");
    printf("  -i, --input <file-path>       Overrides the default input file path with the one provided.\n");
    printf("  --help                        Shows this message.\n");
}

char* AoCLib_ReadInput(void)
{
    FILE* f = fopen(_aoclib_input_path, "rb");
    char* data = NULL;

    if(!f) goto fail;

    if(fseek(f, 0, SEEK_END) != 0) goto fail;

    long ftfs = ftell(f);
    if(ftfs < 0) goto fail;

    size_t size = ftfs;

    if(fseek(f, 0, SEEK_SET) != 0) goto fail;

    data = malloc(size + 1);

    if(!data) goto fail;
    if(fread(data, 1, size, f) != size) goto fail;

    data[size] = '\0';

    fclose(f);
    return data;

fail:
    if(f) fclose(f);
    if(data) free(data);
    printf("Error reading input file file: '%s'.\n", _aoclib_input_path);
    exit(EXIT_FAILURE);
}