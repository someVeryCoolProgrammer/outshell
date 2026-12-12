#include <stdio.h>
#include <string.h>

#include <token.h>

int
token(char *userInput, char **tokens)
{
	char *token = strtok(userInput, " ");

	int amoundOfTokens = 0;

	while (token != NULL) {
		tokens[amoundOfTokens++] = token;
		token = strtok(NULL, " ");
	}

	return amoundOfTokens;
}
