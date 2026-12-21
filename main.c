#include "shell.h"

/**
 * main - entry point of the simple shell
 * @argc: number of arguments
 * @argv: array of arguments
 *
 * Return: status of the last command
 */
int main(int argc, char **argv)
{
	char *line = NULL, *cmd;
	size_t len = 0;
	int count = 0, status = 0;

	(void)argc;
	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, PROMPT, 4);
		if (getline(&line, &len, stdin) == -1)
			break;
		count++;
		cmd = strtok(line, " \t\n");
		if (cmd != NULL)
			status = execute(cmd, line, argv[0], count);
	}
	if (isatty(STDIN_FILENO))
		write(STDOUT_FILENO, "\n", 1);
	free(line);
	return (status);
}
