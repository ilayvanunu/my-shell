#ifndef REDIRECT_H
#define REDIRECT_H

struct redirection
{
    int fd;
    char *file_name;
    int append;
};

// Returns 1 if a redirection was found, 0 if not and -1 on a syntax error.
int find_redirection(char *argv[], struct redirection *redir);

// Opens the file and points redir->fd to it.
// Returns 0, or -1 if the file can't be opened.
int apply_redirection(const struct redirection *redir);

#endif