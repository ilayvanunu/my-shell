#include "builtins.h"
#include "path.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <unistd.h>
#include <errno.h>

struct builtin
{
    const char *name;
    builtin_func func; // pointer to that builtin function
};

static const struct builtin builtins[] = {
    {"exit", builtin_exit},
    {"type", builtin_type},
    {"echo", builtin_echo},
    {"pwd", builtin_pwd},
    {"cd", builtin_cd},
    {NULL, NULL}};

builtin_func find_builtin(const char *name)
{
    for (int i = 0; builtins[i].name != NULL; i++)
    {
        if (strcmp(builtins[i].name, name) == 0)
        {
            return builtins[i].func;
        }
    }
    return NULL;
}

int builtin_exit(char *argv[])
{
    if (argv[1] != NULL)
        exit(atoi(argv[1]));
    exit(0);
}

int builtin_type(char *argv[])
{
    if (argv[1] == NULL)
    {
        printf("type: missing argument\n");
        return 1;
    }

    if (find_builtin(argv[1]) != NULL)
    {
        printf("%s is a shell builtin\n", argv[1]);
        return 0;
    }

    char *file_path = find_in_path(argv[1]);

    // command not found
    if (!file_path)
    {
        printf("%s: not found\n", argv[1]);
        return 1;
    }

    printf("%s is %s\n", argv[1], file_path);
    free(file_path);
    return 0;
}

int builtin_echo(char *argv[])
{
    for (int i = 1; argv[i] != NULL; i++)
    {
        if (i > 1)
        {
            printf(" ");
        }
        printf("%s", argv[i]);
    }
    printf("\n");
    return 0;
}

int builtin_pwd(char *argv[])
{
    (void)argv;
    char cwd[PATH_MAX];
    if (getcwd(cwd, sizeof(cwd)) == NULL)
    {
        perror("pwd");
        return 1;
    }
    printf("%s\n", cwd);
    return 0;
}

int builtin_cd(char *argv[])
{
    const char *target = argv[1];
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