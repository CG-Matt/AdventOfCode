#pragma once

/**
 * Setup function for global state which can later be queried.
 */
void AoCLib_Setup(int day, int argc, char** argv);

void AoCLib_PrintUsage(void);

char* AoCLib_ReadInput(void);

size_t AoCLib_GetLineCount(const char* str);