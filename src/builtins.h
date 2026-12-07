#ifndef BUILTINS_H
#define BUILTINS_H

typedef int (*builtin_func)(char *argv[]);

builtin_func find_builtin(const char *name);
int builtin_exit(char *argv[]);
int builtin_type(char *argv[]);
int builtin_echo(char *argv[]);
int builtin_pwd(char *argv[]);
int builtin_cd(char *argv[]);

#endif