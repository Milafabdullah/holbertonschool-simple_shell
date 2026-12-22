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
	char *line = NULL;
	char *args[MAX_ARGS];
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
		if (split_line(line, args) > 0)
		{
			if (strcmp(args[0], "exit") == 0)
			{
				free(line);
				return (status);
			}
			if (strcmp(args[0], "env") == 0)
				status = print_env();
			else
				status = execute(args, line, argv[0], count);
		}
	}
	if (isatty(STDIN_FILENO))
		write(STDOUT_FILENO, "\n", 1);
	free(line);
	return (status);
}
