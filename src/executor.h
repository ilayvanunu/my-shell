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

// Runs two external programs connected by a pipe (left | right) and waits for both.
// left and right must be NULL-terminated and non-empty (find_pipe guarantees this).
// Returns the exit status of the right command (like bash),
// or 1 if the pipe or a fork could not be created.
// Limitations: exactly two commands, no redirections inside the pipeline,
// and builtins are not run as builtins (they are looked up in PATH instead).
int run_pipeline(char *left[], char *right[]);

#endif