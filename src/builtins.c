#include "builtins.h"
#include "path.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

void handle_type_command(const char *arg)
{
    if (arg == NULL)
    {
        printf("type: missing argument\n");
        return;
    }

    char *commands[] = {"echo", "exit", "type"};
    for (size_t i = 0; i < sizeof(commands) / sizeof(commands[0]); i++)
    {
        if (strcmp(arg, commands[i]) == 0)
        {
            printf("%s is a shell builtin\n", arg);
            return;
        }
    }

    char *file_path = find_in_path(arg);

    // command not found
    if (!file_path)
    {
        printf("%s: not found\n", arg);
        return;
    }

    printf("%s is %s\n", arg, file_path);
    free(file_path);
}