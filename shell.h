#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>

#define PROMPT "($) "
#define MAX_ARGS 64

extern char **environ;

int split_line(char *line, char **args);
int execute(char **args, char *line, char *name, int count);
char *_getenv(const char *name);
char *find_path(char *cmd);
int print_env(void);

#endif /* SHELL_H */
