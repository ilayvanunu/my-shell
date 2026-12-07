#include "builtins.h"
#include "path.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <unistd.h>
#include <errno.h>

void handle_type_command(const char *arg)
{
    if (arg == NULL)
    {
        printf("type: missing argument\n");
        return;
    }

    char *commands[] = {"echo", "exit", "type", "pwd", "cd"};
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

int builtin_pwd(void)
{
    char cwd[PATH_MAX];
    if (getcwd(cwd, sizeof(cwd)) == NULL)
    {
        perror("pwd");
        return 1;
    }
    printf("%s\n", cwd);
    return 0;
}

int builtin_cd(const char *path)
{
    const char *target = path;
    if (target == NULL || strcmp(target, "~") == 0)
    {
        target = getenv("HOME");
        if (target == NULL)
        {
            fprintf(stderr, "cd: HOME not set\n");
            return 1;
        }
    }
    
    if (chdir(target) != 0)
    {
        fprintf(stderr, "cd: %s: %s\n", target, strerror(errno));
        return 1;
    }
    
    return 0;
}