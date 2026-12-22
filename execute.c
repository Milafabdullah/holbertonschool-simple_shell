#include "shell.h"

/**
 * run_child - executes the command inside the child process
 * @path: full path of the command
 * @args: command and its arguments
 * @line: input buffer, freed on failure
 * @name: name of the shell
 * @count: number of the current line
 */
static void run_child(char *path, char **args, char *line, char *name,
		int count)
{
	char *msg = "Permission denied";
	int code = 126;

	execve(path, args, environ);
	if (errno == ENOENT)
	{
		msg = "not found";
		code = 127;
	}
	fprintf(stderr, "%s: %d: %s: %s\n", name, count, args[0], msg);
	free(path);
	free(line);
	_exit(code);
}

/**
 * execute - finds a command and runs it in a child process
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
	char *path;

	path = find_path(args[0]);
	if (path == NULL)
	{
		fprintf(stderr, "%s: %d: %s: not found\n", name, count, args[0]);
		return (127);
	}
	pid = fork();
	if (pid == -1)
	{
		perror(name);
		free(path);
		return (1);
	}
	if (pid == 0)
		run_child(path, args, line, name, count);
	waitpid(pid, &status, 0);
	free(path);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}
