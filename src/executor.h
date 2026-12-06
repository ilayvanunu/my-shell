#ifndef EXECUTOR_H
#define EXECUTOR_H

// Runs an external program in a child process and waits for it to finish.
// argv must be NULL-terminated; argv[0] is the program name, searched in PATH.
// Returns the program's exit code, 127 if it was not found,
// 128 + signal number if it was killed, or 1 if fork failed.
int run_external(char *argv[]);

#endif