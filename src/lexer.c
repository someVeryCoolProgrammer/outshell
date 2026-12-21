#include <string.h>

#include <lexer.h>

// This lexer will be rewritten soon.
int
lexer(char *user_input, char **lexemes)
{
	char *lexeme = strtok(user_input, " ");

	int i = 0;

	static const int BUFFER = 4096;

	while (lexeme != NULL && i < BUFFER) {
		lexemes[i++] = lexeme;
		lexeme = strtok(NULL, " ");
	}

	return i;
}
