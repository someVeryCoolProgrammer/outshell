#include <stdio.h>
#include <string.h>

#include "token.h"

#define INPUT_SIZE 4096
#define TOKEN_COUNT 1024

int
main(int argc, char **argv)
{
	char input[INPUT_SIZE];
	char *tokens[TOKEN_COUNT];

	if (argc != 2 || strlen(argv[1]) >= sizeof(input)) {
		return 1;
	}

	strcpy(input, argv[1]);

	int count = token(input, tokens);

	printf("%d\n", count);
	for (int i = 0; i < count; i++) {
		printf("%s\n", tokens[i]);
	}

	return 0;
}
