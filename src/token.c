#include <stdio.h>
#include <string.h>

#include <token.h>

int
token(char *userInput, char **tokens)
{
	char *token = strtok(userInput, " ");

	int amoundOfTokens = 0;

	static const int BUFFER = 4096;

	while (token != NULL && amoundOfTokens < BUFFER) {
		tokens[amoundOfTokens++] = token;
		token = strtok(NULL, " ");
	}

	return amoundOfTokens;
}
