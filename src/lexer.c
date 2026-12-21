#include <string.h>
#include <utils/buffer_size.h>

#include "lexer.h"

// This lexer will be rewritten soon.
int
lexer(char *user_input, char **lexemes)
{
	char *lexeme = strtok(user_input, " ");

	int i = 0;

	while (lexeme != NULL && i < BUFFER) {
		lexemes[i++] = lexeme;
		lexeme = strtok(NULL, " ");
	}

	return i;
}
