#include "wrappers.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void *xmalloc(size_t size)
{
    void *ptr = malloc(size);
    if (ptr == NULL)
    {
        fprintf(stderr, "malloc failed\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

char *xstrdup(const char *source)
{
    char *dest = strdup(source);
    if (dest == NULL)
    {
        fprintf(stderr, "strdup failed\n");
        exit(EXIT_FAILURE);
    }
    return dest;
}