#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

/**
 * Reads contents of a file.
 * This functions returns a malloced pointer.
 * @param path Path to the file to read
 * @return Null-terminated string with the contents of the file if successful, ```NULL``` otherwise.
 */
char* ReadFile(const char* path)
{
    // Initialise stat struct and open file
    struct stat file_info;
    FILE* file = fopen(path, "r");
    
    // Return if the file was not opened correctly
    if(!file) return NULL;

    // Get info about the file, we're only interested in the size
    stat(path, &file_info);

    // The input file should be a text file with no null bytes, ie. a string.
    // Therefore it should be ok to add 1 to the size and null terminate it.
    char* file_contents = (char*)malloc(file_info.st_size + 1);
    fread(file_contents, 1, file_info.st_size, file);
    file_contents[file_info.st_size] = '\0';
    fclose(file);

    return file_contents;
}

/**
 * This function is an extension of the `ReadFile` function.
 * Reads the provided input file and returns its contents.
 * Will exit the program if an error occurs.
 * This functions returns a malloced pointer.
 * @param argc Number of arguments
 * @param argv Pointer to the arguments
 * @return Null-terminated string with the contents of the file if successful, ```NULL``` otherwise.
 */
char* GetInput(int argc, char** argv)
{
    if(argc < 2)
    {
        puts("Please provide a file name to execute.");
        exit(EXIT_FAILURE);
    }

    char* data = ReadFile(argv[1]);

    if(!data)
    {
        puts("Unable to open input file for reading.");
        exit(EXIT_FAILURE);
    }

    return data;
}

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
