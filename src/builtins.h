#ifndef BUILTINS_H
#define BUILTINS_H

void handle_type_command(const char *arg);
int builtin_pwd(void);
int builtin_cd(const char *path);

#endif