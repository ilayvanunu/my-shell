#include "executor.h"
#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>

int run_external(char *argv[])
{
    pid_t pid = fork();
    if (pid < 0)
    {
        // fork failed: no child was created
        perror("fork");
        return 1;
    }
    else if (pid == 0)
    {
        // Child: replace this process with the program. On success, execvp never returns.
        execvp(argv[0], argv);

        // Reached only if execvp failed.
        // _exit (not exit) so the child doesn't flush stdio buffers copied from the parent.
        fprintf(stderr, "%s: command not found\n", argv[0]);
        _exit(127);
    }
    else
    {
        // Parent: wait for the child to finish and collect its status
        int status;
        waitpid(pid, &status, 0);

        // Exited normally: return its exit code
        if (WIFEXITED(status))
            return WEXITSTATUS(status);

        // Killed by a signal: shell convention is 128 + signal number
        return 128 + WTERMSIG(status);
    }
}