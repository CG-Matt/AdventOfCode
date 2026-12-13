#pragma once

/**
 * Header file intended including a matrix structure and a helper functions
 */

#include <stdlib.h>

typedef struct {
    size_t length;
    size_t width;
    size_t* data;
} Matrix;

int MatrixInit(Matrix* m, size_t length, size_t width)
{
    m->length = length;
    m->width = width;
    m->data = malloc(sizeof(size_t) * length * (width + 1));

    return m->data != NULL;
}

void MatrixSetRowLength(Matrix* m, size_t y, size_t size)
{
    // +1 Accounts for the additional column in the matrix to store the length of each row
    m->data[y * (m->width + 1)] = size;
}

void MatrixSetValue(Matrix* m, size_t x, size_t y, size_t data)
{
    // +1 Accounts for the additional column in the matrix to store the length of each row
    m->data[y * (m->width + 1) + (x + 1)] = data;
}

size_t MatrixGetRowLength(Matrix* m, size_t y)
{
    return m->data[y * (m->width + 1)];
}

size_t MatrixGetValue(Matrix* m, size_t x, size_t y)
{
    return m->data[y * (m->width + 1) + (x + 1)];
}

size_t* MatrixGetRow(Matrix* m, size_t y)
{
    return m->data + (y * (m->width + 1) + 1);
}

void MatrixFree(Matrix* m)
{
    free(m->data);
}