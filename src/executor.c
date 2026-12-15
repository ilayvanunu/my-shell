#include "executor.h"
#include "redirect.h"
#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>

[[noreturn]] static void exec_command(char *argv[])
{
    // On success, execvp never returns.
    execvp(argv[0], argv);

    // Reached only if execvp failed.
    // _exit (not exit) so the child doesn't flush stdio buffers copied from the parent.
    fprintf(stderr, "%s: command not found\n", argv[0]);
    _exit(127);
}

static int wait_for_child(pid_t pid)
{
    int status;
    waitpid(pid, &status, 0);

    // Exited normally: return its exit code
    if (WIFEXITED(status))
        return WEXITSTATUS(status);

    // Killed by a signal: shell convention is
    // 128 + signal number
    return 128 + WTERMSIG(status);
}

int run_external(char *argv[], const struct redirection *redir)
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
        // Child: replace this process with the program.
        if (redir != NULL && apply_redirection(redir) == -1)
        {
            _exit(1);
        }

        exec_command(argv);
    }
    else
    {
        // Parent: wait for the child to finish and collect its status
        return wait_for_child(pid);
    }
}

int run_builtin(builtin_func f, char *argv[], const struct redirection *redir)
{
    if (redir == NULL)
    {
        return f(argv);
    }

    int saved = dup(redir->fd);
    if (saved == -1)
    {
        perror("dup");
        return 1;
    }

    if (apply_redirection(redir) == -1)
    {
        close(saved);
        return 1;
    }

    int exit_status = f(argv);
    if (dup2(saved, redir->fd) == -1)
    {
        perror("dup2");
    }
    close(saved);
    return exit_status;
}

int run_pipeline(char *left[], char *right[])
{
    // fds[0] is the read end, fds[1] the write end.
    // Created before forking, so both children inherit it.
    int fds[2];
    if (pipe(fds) == -1)
    {
        perror("pipe");
        return 1;
    }

    pid_t child1 = fork();
    if (child1 < 0)
    {
        // No child exists yet: only the pipe needs cleanup
        close(fds[0]);
        close(fds[1]);

        perror("fork");
        return 1;
    }
    if (child1 == 0)
    {
        // Left command: its stdout goes into the pipe
        if (dup2(fds[1], 1) == -1)
        {
            perror("dup2");
            _exit(1);
        }
        // Every process closes every pipe fd it doesn't need after dup2,
        // otherwise the reader never sees EOF and the shell hangs.
        close(fds[0]);
        close(fds[1]);

        exec_command(left);
    }

    pid_t child2 = fork();
    if (child2 < 0)
    {
        // Close the pipe before waiting: if the parent kept a read end open,
        // child1 could block forever on a full pipe (deadlock).
        close(fds[0]);
        close(fds[1]);

        waitpid(child1, NULL, 0);
        perror("fork");
        return 1;
    }
    if (child2 == 0)
    {
        // Right command: its stdin comes from the pipe
        if (dup2(fds[0], 0) == -1)
        {
            perror("dup2");
            _exit(1);
        }
        close(fds[0]);
        close(fds[1]);

        exec_command(right);
    }

    // Parent: close its copies of the pipe, so the right command gets EOF
    // once the left one finishes
    close(fds[0]);
    close(fds[1]);

    // Collect both children (no zombies). A pipeline's status is its last command's.
    waitpid(child1, NULL, 0);
    return wait_for_child(child2);
}