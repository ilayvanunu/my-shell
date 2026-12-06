#include "parser.h"
#include <string.h>

int parse_input(char *input, char *argv[], int max_args)
{
    int argc = 0;
    char *word = strtok(input, " \t");

    while (word != NULL) 
    {
        if (argc >= max_args - 1)
            return -1;

        argv[argc] = word;
        argc++;

        word = strtok(NULL, " \t");
    }

    argv[argc] = NULL;
    return argc;
}