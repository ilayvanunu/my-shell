#include "executor.h"
#include "redirect.h"
#include "wrappers.h"
#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

[[noreturn]] static void exec_command(char *argv[])
{
    // The child inherited the shell's Ctrl-C handler: restore the default (die),
    // so Ctrl-C stops the program. exec would reset a handler by itself, but a
    // Ctrl-C between fork and exec would still run the shell's handler here.
    signal(SIGINT, SIG_DFL);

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

int run_pipeline(char **cmds[], const struct redirection *redirs[], int count)
{
    // Read end of the previous command's pipe: the next command's stdin.
    // It is the only fd kept between iterations; -1 means "no previous pipe".
    int prev_read = -1;

    // Every child's pid, so all of them can be waited for after the loop
    // (waiting inside the loop would deadlock: the commands must run at the same time).
    pid_t *pids = xmalloc(count * sizeof *pids);
    int started = 0;   // how many children actually exist
    int status = 1;    // stays 1 if the pipeline couldn't fully start

    // On an error, break (not return), so the cleanup after the loop always runs.
    for (int i = 0; i < count; i++)
    {
        int is_last = (i == count - 1);
        int fds[2];   // fds[0] is the read end, fds[1] the write end

        // Every command except the last gets a new pipe to write into
        if (!is_last)
        {
            if (pipe(fds) == -1)
            {
                perror("pipe");
                break;
            }
        }

        pid_t pid = fork();
        if (pid < 0)
        {
            perror("fork");
            // The new pipe has no users yet: close both ends
            if (!is_last)
            {
                close(fds[0]);
                close(fds[1]);
            }
            break;
        }
        if (pid == 0)
        {
            // Child: read from the previous pipe (the first command keeps the terminal)
            if (prev_read != -1)
            {
                if (dup2(prev_read, STDIN_FILENO) == -1)
                {
                    perror("dup2");
                    _exit(1);
                }

                close(prev_read);
                prev_read = -1;
            }
            // Write into the new pipe (the last command keeps the terminal)
            if (!is_last)
            {
                if (dup2(fds[1], STDOUT_FILENO) == -1)
                {
                    perror("dup2");
                    _exit(1);
                }
                // Every process closes every pipe fd it doesn't need after dup2,
                // otherwise the next command never sees EOF and the shell hangs.
                close(fds[0]);
                close(fds[1]);
            }
            // Redirection after the pipe setup: the last dup2 onto an fd wins,
            // so "> file" overrides the pipe. apply_redirection prints its own error.
            if (redirs[i] != NULL && apply_redirection(redirs[i]) == -1)
            {
                _exit(1);
            }
            exec_command(cmds[i]);
        }

        // Parent: remember the child, so it can be waited for
        pids[started++] = pid;

        // The previous pipe's read end now belongs to this child only.
        // Set to -1 after closing, so it is never closed twice.
        if (prev_read != -1)
        {
            close(prev_read);
            prev_read = -1;
        }

        // Only this child writes into the new pipe; its read end is the next command's stdin
        if (!is_last)
        {
            close(fds[1]);
            prev_read = fds[0];
        }
    }

    // Only after a break: close the read end nobody will use, so the earlier
    // commands get SIGPIPE or EOF instead of blocking forever (and wait doesn't hang)
    if (prev_read != -1)
        close(prev_read);

    // Collect every started child (no zombies). A pipeline's status is its last command's.
    for (int i = 0; i < started; i++)
    {
        int s = wait_for_child(pids[i]);
        if (i == count - 1)
            status = s;
    }
    free(pids);
    return status;
}
