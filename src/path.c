#include "path.h"
#include "wrappers.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

char *find_in_path(const char *name)
{
    char *env_path = getenv("PATH");
    if (env_path == NULL)
    {
        return NULL;
    }
    char *path_copy = xstrdup(env_path);

    char *dir = strtok(path_copy, ":");
    while (dir != NULL)
    {
        size_t size = strlen(dir) + strlen(name) + 2;
        char *file_path = xmalloc(size);
        snprintf(file_path, size, "%s/%s", dir, name);
        if (access(file_path, X_OK) == 0)
        {
            free(path_copy);
            return file_path;
        }

        // move to the next directory
        free(file_path);
        dir = strtok(NULL, ":");
    }

    free(path_copy);
    return NULL;
}