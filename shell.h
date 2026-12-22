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

int execute(char *cmd, char *line, char
int execute(char **args, char *line, char *name, int count);
 *name, int count);

#endif /* SHELL_H */
