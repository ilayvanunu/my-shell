#ifndef PARSER_H
#define PARSER_H

// Splits input into words, handling single quotes ('...' keeps spaces, quotes are removed).
// Modifies input in place; the argv pointers point into input and end with NULL.
// Returns the number of words (argc), or -1 if there are more than max_args - 1.
int parse_input(char *input, char *argv[], int max_args);

// Finds |, cuts argv there, and returns:
// - the index where the right command starts;
// - 0 if there's no pipe;
// - -1 on a syntax error.
int find_pipe(char *argv[]);

#endif