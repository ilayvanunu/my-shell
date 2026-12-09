#include "redirect.h"
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>

static void read_redir_operator(const char *operator, struct redirection *redir)
{
    redir->fd = operator[0] == '2' ? 2 : 1;
    redir->append = strstr(operator, ">>") != NULL; // strstr return 1 or 0
}

int find_redirection(char *argv[], struct redirection *redir)
{
    for (int i = 0; argv[i] != NULL; i++)
    {
        if (strcmp(argv[i], ">") == 0 ||
            strcmp(argv[i], "1>") == 0 ||
            strcmp(argv[i], "2>") == 0 ||
            strcmp(argv[i], ">>") == 0 ||
            strcmp(argv[i], "1>>") == 0 ||
            strcmp(argv[i], "2>>") == 0)
        {
            read_redir_operator(argv[i], redir);
            if (argv[i + 1] != NULL)
            {
                redir->file_name = argv[i + 1];
                argv[i] = NULL;
                return 1;
            }
            return -1;
        }
    }
    return 0;
}

int apply_redirection(const struct redirection *redir)
{
    // create flags
    int flags = O_WRONLY | O_CREAT;
    if (redir->append)
        flags |= O_APPEND;
    else
        flags |= O_TRUNC;

    // creates new fd in tmp_fd 
    // (owner read/write and others read)
    int tmp_fd = open(redir->file_name, flags, 0644); 
    if (tmp_fd == -1)
    {
        perror(redir->file_name);
        return -1;
    }

    // set the fd in the right spot
    if (dup2(tmp_fd, redir->fd) == -1) 
    {
        close(tmp_fd);
        perror("dup2");
        return -1;
    }
    
    close(tmp_fd); 
    return 0;
}