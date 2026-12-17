#include <stdio.h>
#include <string.h>
#include "builtins.h"
#include "parser.h"
#include "executor.h"
#include "redirect.h"

#define MAX_INPUT_SIZE 1024
#define MAX_ARGS 64
#define MAX_CMDS 16

// For each of the 'count' commands, looks for a redirection and cuts it out of cmds[i].
// Fills redirs[i] and sets redir_ptrs[i] to &redirs[i], or to NULL if there is none.
// Returns 0, or -1 on a syntax error (a bad redirection, or a command that is only
// a redirection, e.g. "> out | wc").
static int find_pipeline_redirections(char **cmds[], int count, 
                                      struct redirection redirs[], 
                                      const struct redirection *redir_ptrs[])
{
  for (int i = 0; i < count; i++)
  {
    int found = find_redirection(cmds[i], &redirs[i]);
    if (found == -1 || cmds[i][0] == NULL)
      return -1;

    redir_ptrs[i] = found ? &redirs[i] : NULL;
  }
  return 0;
}

int main(void)
{
  // Flush after every printf
  setbuf(stdout, NULL);
  char input[MAX_INPUT_SIZE];

  while (1)
  {
    printf("$ ");

    // wait for user input
    if (fgets(input, MAX_INPUT_SIZE, stdin) == NULL)
    {
      printf("\n");
      break;
    }

    // Remove the newline character from the input
    input[strcspn(input, "\n")] = '\0';

    // Parse Input to argv
    char *argv[MAX_ARGS];
    int argc = parse_input(input, argv, MAX_ARGS);
    if (argc == 0)
    {
      continue;
    }
    if (argc < 0)
    {
      fprintf(stderr, "too many arguments.\n");
      continue;
    }

    // Handle pipeline
    char **cmds[MAX_CMDS];
    int num_of_cmds = split_pipeline(argv, cmds, MAX_CMDS);
    if (num_of_cmds == -1)
    {
      fprintf(stderr, "syntax error\n");
      continue;
    }
    if (num_of_cmds > 0)
    {
      // Find every command's redirection before starting any command,
      // so a syntax error stops the whole pipeline before anything runs
      struct redirection redirs[MAX_CMDS];             // storage, one per command
      const struct redirection *redir_ptrs[MAX_CMDS];  // &redirs[i], or NULL if none
      if (find_pipeline_redirections(cmds, num_of_cmds, redirs, redir_ptrs) == -1)
      {
        fprintf(stderr, "syntax error\n");
        continue;
      }
      
      run_pipeline(cmds, redir_ptrs, num_of_cmds);
      continue;
    }

    struct redirection redir;
    int is_redir = find_redirection(argv, &redir);
    if (is_redir == -1 || argv[0] == NULL)
    {
      fprintf(stderr, "syntax error\n");
      continue;
    }

    // Handle builtins
    builtin_func f = find_builtin(argv[0]);
    if (f != NULL)
    {
      run_builtin(f, argv, is_redir ? &redir : NULL);
    }

    // Handle external program
    else
    {
      run_external(argv, is_redir ? &redir : NULL);
    }
  }

  return 0;
}
