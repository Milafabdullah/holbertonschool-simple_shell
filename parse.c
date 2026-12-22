#include "shell.h"

/**
 * split_line - splits a line into words
 * @line: the line to split
 * @args: array that receives the words
 *
 * Return: number of words found
 */
int split_line(char *line, char **args)
{
	int i = 0;
	char *tok;

	tok = strtok(line, " \t\n");
	while (tok != NULL && i < MAX_ARGS - 1)
	{
		args[i] = tok;
		i++;
		tok = strtok(NULL, " \t\n");
	}
	args[i] = NULL;
	return (i);
}
