#include <stdio.h>
#include <string.h>

#include <token.h>

int
token(char *userInput, char *tokens[])
{
	/*
	 * Args:
	 *      userInput: Contents of what the user typed.
	 *      tokens:    Array to store tokenized user input.
	 *
	 * Returns:
	 *	Amount of tokens.
	 * */

	char *token = strtok(userInput, " ");

	int amoundOfTokens = 0;

	while (token != NULL) {
		tokens[amoundOfTokens++] = token;
		token = strtok(NULL, " ");
	}

	return amoundOfTokens;
}
