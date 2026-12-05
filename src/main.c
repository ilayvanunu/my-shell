#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "wrappers.h"

#define MAX_INPUT_SIZE 1024

void handle_type_command(char *arg)
{
  if (arg == NULL)
  {
    printf("type: missing argument\n");
    return;
  }

  char *commands[] = {"echo", "exit", "type"};
  for (size_t i = 0; i < sizeof(commands) / sizeof(commands[0]); i++)
  {
    if (strcmp(arg, commands[i]) == 0)
    {
      printf("%s is a shell builtin\n", arg);
      return;
    }
  }

  char *env_path = getenv("PATH");
  if (env_path == NULL)
  {
    printf("%s: not found\n", arg);
    return;
  }
  char *path_copy = xstrdup(env_path);

  int found = 0;
  char *dir = strtok(path_copy, ":");
  while (dir != NULL)
  {
    size_t size = strlen(dir) + strlen(arg) + 2;
    char *file_path = xmalloc(size);
    snprintf(file_path, size, "%s/%s", dir, arg);
    if (access(file_path, X_OK) == 0)
    {
      printf("%s is %s\n", arg, file_path);
      found = 1;
      free(file_path);
      break;
    }
    else
    {
      free(file_path);
    }

    dir = strtok(NULL, ":");
  }

  free(path_copy);

  // command not found
  if (!found)
  {
    printf("%s: not found\n", arg);
  }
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
