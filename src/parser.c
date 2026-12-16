#include "parser.h"
#include <stddef.h>
#include <string.h>

enum parse_state
{
    STATE_NORMAL,
    STATE_SINGLE_QUOTE,
    STATE_DOUBLE_QUOTE
};

// Starts a new word at `write` unless one is already open.
// Returns 0 on success, or -1 if there is no room left in argv
// (one slot is always kept for the terminating NULL).
static int start_word(char *argv[], int *argc, int max_args, int *in_word, char *write)
{
    if (*in_word)
        return 0;

    if (*argc >= max_args - 1)
        return -1;

    argv[*argc] = write;
    (*argc)++;
    *in_word = 1;
    return 0;
}

int parse_input(char *input, char *argv[], int max_args)
{
    enum parse_state state = STATE_NORMAL;
    int argc = 0;
    int in_word = 0;     // has the current word started?
    char *write = input; // where the next kept character goes (never ahead of read)

    for (char *read = input; *read != '\0'; read++)
    {
        char c = *read;

        switch (state)
        {
        case STATE_NORMAL:
            if (c == ' ' || c == '\t')
            {
                // A space ends the current word, if one is open
                if (in_word)
                {
                    *write = '\0';
                    write++;
                    in_word = 0;
                }
            }
            else if (c == '\'' || c == '"')
            {
                // A quote starts (or continues) a word; the quote itself is not copied
                if (start_word(argv, &argc, max_args, &in_word, write) < 0)
                    return -1;
                state = c == '\'' ? STATE_SINGLE_QUOTE : STATE_DOUBLE_QUOTE;
            }
            else if (c == '\\')
            {
                char next_char = *(read + 1);
                if (next_char != '\0')
                {
                    read++;
                    // Backslash: copy the next character literally
                    if (start_word(argv, &argc, max_args, &in_word, write) < 0)
                        return -1;
                    *write = next_char;
                    write++;
                }
            }
            else
            {
                // A regular character: start a word if needed, then copy it
                if (start_word(argv, &argc, max_args, &in_word, write) < 0)
                    return -1;
                *write = c;
                write++;
            }
            break;

        case STATE_SINGLE_QUOTE:
            if (c == '\'')
            {
                // Closing quote: back to normal, don't copy it
                state = STATE_NORMAL;
            }
            else
            {
                // Inside single quotes everything is literal, spaces too
                *write = c;
                write++;
            }
            break;

        case STATE_DOUBLE_QUOTE:
            // Closing quote
            if (c == '"')
            {
                state = STATE_NORMAL;
            }
            // Backslash escapes only \" and \\ here
            else if (c == '\\')
            {
                char next_char = *(read + 1);
                if (next_char == '"' || next_char == '\\')
                {
                    read++;
                    *write = next_char;
                    write++;
                }
                else
                {
                    *write = c;
                    write++;
                }
            }
            // Anything else is literal
            else
            {
                *write = c;
                write++;
            }
            break;
        }
    }

    // Close the last word, if one is still open.
    // An unclosed quote is treated as if it were closed at the end of the line.
    if (in_word)
        *write = '\0';

    argv[argc] = NULL;
    return argc;
}

int split_pipeline(char *argv[], char **cmds[], int max_cmds)
{
    // The first command always starts at argv[0]
    cmds[0] = argv;
    int cmds_count = 1;

    // The loop condition checks argv[i] after i++, so it never stops on the NULL
    // written below at argv[i]: only on the real NULL at the end of argv.
    for (int i = 0; argv[i] != NULL; i++)
    {
        if (strcmp(argv[i], "|") == 0)
        {
            // Syntax error if a command would be empty:
            // - i == 0: nothing before the first | ("| b")
            // - argv[i-1] == NULL: the previous word was a | we already replaced with NULL ("a | | b")
            // - argv[i+1] == NULL: nothing after the | ("a |")
            if (i == 0 || argv[i-1] == NULL || argv[i+1] == NULL)
            {
                return -1;
            }

            // Too many commands: checked before writing, so cmds never overflows
            if (cmds_count >= max_cmds)
            {
                return -1;
            }

            argv[i] = NULL;                  // ends the previous command
            cmds[cmds_count] = &argv[i+1];   // the next command starts after the |
            cmds_count++;
        }
    }

    // A single command means there was no pipe
    return cmds_count > 1 ? cmds_count : 0;
}