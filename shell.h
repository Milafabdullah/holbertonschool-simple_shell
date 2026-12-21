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

extern char **environ;

int execute(char *cmd, char *line, char *name, int count);

#endif /* SHELL_H */
