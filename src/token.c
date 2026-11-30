#include <stdio.h>
#include <string.h>

#include "token.h"

int
token(char *userInput, char *tokens[])
{
	/*
	 * Tokenize input.
	 *
	 * Args:
	 *      userInput: Command the user typed.
	 *      tokens:    Array to store tokenized user input.
	 *
	 * Returns:
	 *	Amount of tokens.
	 * */

	char *token = strtok(userInput, " '");

	int i = 0;

	while (token != NULL) {
		tokens[i++] = token;
		token = strtok(NULL, " ");
	}
	return i;
}
