#include <stdio.h>
#include <string.h>
#include "builtins.h"
#include "parser.h"
#include "executor.h"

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

    // exit the shell if the user types "exit"
    if (strcmp(argv[0], "exit") == 0)
    {
      break;
    }

    // Handle the "type" command
    else if (strcmp(argv[0], "type") == 0)
    {
      handle_type_command(argv[1]);
    }

    // Handle the "echo" command
    else if (strcmp(argv[0], "echo") == 0)
    {
      if (argv[1] == NULL)
      {
        printf("\n");
        continue;
      }
      // prints the text
      for (int i = 1; i < argc - 1; i++)
      {
        printf("%s ", argv[i]);
      }
      printf("%s\n", argv[argc - 1]);
    }

    
    else if (strcmp(argv[0], "pwd") == 0)
    {
      builtin_pwd();
    }

    else if (strcmp(argv[0], "cd") == 0)
    {
      builtin_cd(argv[1]);
    }

    // run an external program
    else
    {
      run_external(argv);
    }
  }

  return 0;
}
