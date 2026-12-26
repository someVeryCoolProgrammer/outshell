#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <utils/buffer_size.h>

#include "lexer.h"

size_t
lexer(char *user_input, char **tokens)
{
	size_t i = 0;

	size_t len = strlen(user_input);

	tokens[i] = &user_input[0];

	for (size_t j = 0; j < len; j++) {
		if (user_input[j] == ' ') {
			i++;
			user_input[j] = '\0';
			tokens[i] = &user_input[j + 1];
		}
	}

	/* Increment i by one because argc starts at 0. */
	return ++i;
}
