#include "shell.h"

/**
 * run_child - executes the command inside the child process
 * @args: command and its arguments
 * @line: input buffer, freed on failure
 * @name: name of the shell
 * @count: number of the current line
 */
static void run_child(char **args, char *line, char *name, int count)
{
	char *msg = "Permission denied";
	int code = 126;

	execve(args[0], args, environ);
	if (errno == ENOENT)
	{
		msg = "not found";
		code = 127;
	}
	fprintf(stderr, "%s: %d: %s: %s\n", name, count, args[0], msg);
	free(line);
	_exit(code);
}

/**
 * execute - runs a command in a child process
 * @args: command and its arguments
 * @line: input buffer
 * @name: name of the shell
 * @count: number of the current line
 *
 * Return: exit status of the command
 */
int execute(char **args, char *line, char *name, int count)
{
	pid_t pid;
	int status = 0;

	pid = fork();
	if (pid == -1)
	{
		perror(name);
		return (1);
	}
	if (pid == 0)
		run_child(args, line, name, count);
	waitpid(pid, &status, 0);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}
