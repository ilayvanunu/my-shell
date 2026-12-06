#ifndef PARSER_H
#define PARSER_H

// modifies input, argv pointers point into input, returns argc or -1
int parse_input(char *input, char *argv[], int max_args);

#endif