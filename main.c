#include "shell.h"

/**
 * main - entry point of the simple shell
 *
 * Return: 0 on success
 */
int main(void)
{
	char *line = NULL;
	size_t len = 0;
	ssize_t nread;

	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, PROMPT, 4);

		nread = getline(&line, &len, stdin);
		if (nread == -1)
			break;

		write(STDOUT_FILENO, line, nread);
	}

	if (isatty(STDIN_FILENO))
		write(STDOUT_FILENO, "\n", 1);

	free(line);
	return (0);
}
