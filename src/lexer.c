#include <stdio.h>
#include <string.h>

#include <lexer.h>

// This lexer will be re written soon.
int
lexer(char *userInput, char **lexemes)
{
	char *lexeme = strtok(userInput, " ");

	int amountOfLexemes = 0;

	static const int BUFFER = 4096;

	while (lexeme != NULL && amountOfLexemes < BUFFER) {
		lexemes[amountOfLexemes++] = lexeme;
		lexeme = strtok(NULL, " ");
	}

	return amountOfLexemes;
}
