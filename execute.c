#include "shell.h"

/**
 * run_child - executes the command inside the child process
 * @cmd: path of the program to run
 * @line: input buffer, freed on failure
 * @name: name of the shell
 * @count: number of the current line
 */
static void run_child(char *cmd, char *line, char *name, int count)
{
	char *args[2];
	char *msg = "Permission denied";
	int code = 126;

	args[0] = cmd;
	args[1] = NULL;
	execve(cmd, args, environ);
	if (errno == ENOENT)
	{
		msg = "not found";
		code = 127;
	}
	fprintf(stderr, "%s: %d: %s: %s\n", name, count, cmd, msg);
	free(line);
	_exit(code);
}

/**
 * execute - runs a command in a child process
 * @cmd: path of the program to run
 * @line: input buffer
 * @name: name of the shell
 * @count: number of the current line
 *
 * Return: exit status of the command
 */
int execute(char *cmd, char *line, char *name, int count)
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
		run_child(cmd, line, name, count);
	waitpid(pid, &status, 0);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}
