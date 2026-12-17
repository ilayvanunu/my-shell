#ifndef EXECUTOR_H
#define EXECUTOR_H

#include "redirect.h"
#include "builtins.h"

// Runs an external program in a child process and waits for it to finish.
// argv must be NULL-terminated; argv[0] is the program name, searched in PATH.
// redir should be NULL if there is no redirection needed.
// Returns the program's exit code, 127 if it was not found,
// 128 + signal number if it was killed, or 1 if fork failed.
int run_external(char *argv[], const struct redirection *redir);

// Runs a builtin in the shell process itself (no fork).
// If redir is not NULL, the redirection is applied only while the builtin runs,
// and the original file descriptor is restored afterwards.
// Returns the builtin's exit status, or 1 if the redirection could not be set up.
int run_builtin(builtin_func f, char *argv[], const struct redirection *redir);

// Runs 'count' commands as a pipeline (cmd1 | cmd2 | ... | cmdN): all of them run
// at the same time, each one's stdout connected to the next one's stdin by a pipe.
// Waits for all of them before returning.
// Each cmds[i] must be NULL-terminated and non-empty (split_pipeline guarantees this).
// If redirs[i] is not NULL, it is applied to command i after the pipe setup,
// so it wins: in "a > f | b", a's output goes to f and b gets nothing.
// Returns the exit status of the last command (like bash),
// or 1 if a pipe or a fork failed (the commands already started are still waited for).
// Limitation: builtins are not run as builtins (they are looked up in PATH instead).
int run_pipeline(char **cmds[], const struct redirection *redirs[], int count);

#endif
