#ifndef PARSER_H
#define PARSER_H

// Splits input into words on spaces, handling quotes and backslashes like a shell:
// - '...': everything inside is literal, spaces and backslashes too;
// - "...": spaces are kept, and a backslash escapes only \" and \\;
// - outside quotes, a backslash makes the next character literal (e.g. "\ " keeps a space).
// The quotes and escaping backslashes are removed from the words.
// Modifies input in place; the argv pointers point into input and end with NULL.
// Returns the number of words (argc), or -1 if there are more than max_args - 1.
int parse_input(char *input, char *argv[], int max_args);

// Splits argv on "|" into separate commands, in place: each "|" is replaced with NULL,
// and cmds[i] points to the start of the i-th command inside argv.
// Returns the number of commands (2 or more) if there is a pipe,
// 0 if there is no pipe (argv is left unchanged),
// or -1 on a syntax error (an empty command, e.g. "| a", "a |", "a | | b")
// or if there are more than max_cmds commands.
int split_pipeline(char *argv[], char **cmds[], int max_cmds);


#endif
