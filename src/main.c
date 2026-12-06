#include <stdio.h>
#include <string.h>
#include "builtins.h"

#define MAX_INPUT_SIZE 1024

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

    // Split the input into command and arguments
    char *command = strtok(input, " ");
    char *arg = strtok(NULL, "");
    if (command == NULL)
      continue;

    // exit the shell if the user types "exit"
    if (strcmp(command, "exit") == 0)
    {
      break;
    }

    // Handle the "type" command
    else if (strcmp(command, "type") == 0)
    {
      handle_type_command(arg);
    }

    // Handle the "echo" command
    else if (strcmp(command, "echo") == 0)
    {
      if (arg == NULL)
      {
        printf("\n");
      }
      else
      {
        printf("%s\n", arg);
      }
    }

    // handle unknown commands
    else
    {
      printf("%s: command not found\n", command);
    }
  }

  return 0;
}
