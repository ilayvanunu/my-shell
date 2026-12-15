#include <stdio.h>
#include <string.h>
#include "builtins.h"
#include "parser.h"
#include "executor.h"
#include "redirect.h"

#define MAX_INPUT_SIZE 1024
#define MAX_ARGS 64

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

    int right = find_pipe(argv);
    if (right == -1)
    {
      fprintf(stderr, "syntax error\n");
      continue;
    }
    if (right > 0)
    {
      run_pipeline(argv, &argv[right]);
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
