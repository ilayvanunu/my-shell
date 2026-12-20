#include "builtins.h"
#include "parser.h"
#include "executor.h"
#include "redirect.h"
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>


#define MAX_INPUT_SIZE 1024
#define MAX_ARGS 64
#define MAX_CMDS 16

// 1 while the shell waits for the user to type a command, 0 while a command runs.
// Global, because a signal handler can't receive any arguments but the signal number.
// sig_atomic_t: read and written in one step, so the handler never sees half a value.
// volatile: it changes "behind the compiler's back", so always read it from memory.
static volatile sig_atomic_t at_prompt = 0;

// Runs when Ctrl-C is pressed: the shell survives.
// At the prompt it prints a fresh prompt; while a command runs it only ends the line,
// because the main loop prints the prompt itself once the command has died.
// A handler can interrupt the shell anywhere (even inside printf),
// so it may only call async-signal-safe functions, like write (not printf).
static void handle_sigint(int sig)
{
  (void)sig;   // unused: this handler is only installed for SIGINT
  if (at_prompt)
    write(STDOUT_FILENO, "\n$ ", 3);
  else
    write(STDOUT_FILENO, "\n", 1);
}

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

  // Ctrl-C is sent to every foreground process, the shell included:
  // handle it instead of dying, so only the running program dies
  // (children reset it to the default in exec_command).
  // SA_RESTART: after the handler, the interrupted fgets/waitpid continues
  // instead of failing with EINTR (fgets would return NULL and the shell would exit).
  struct sigaction sa = {0};   // {0}: every field starts at zero, not garbage
  sa.sa_handler = handle_sigint;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = SA_RESTART;
  sigaction(SIGINT, &sa, NULL);

  while (1)
  {
    // From here until fgets returns, Ctrl-C should print a fresh prompt
    at_prompt = 1;
    printf("$ ");
    

    // wait for user input
    if (fgets(input, MAX_INPUT_SIZE, stdin) == NULL)
    {
      printf("\n");
      break;
    }

    // A command is about to run: Ctrl-C now only ends the line
    at_prompt = 0;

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
