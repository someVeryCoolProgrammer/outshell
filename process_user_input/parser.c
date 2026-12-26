#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <utils/buffer_size.h>

#include "lexer.h"
#include "parser.h"
#include <commands/commands.h>
#include <launch_program/launch.h>
#include <utils/get_current_directory.h>

void
parser(void)
{
	Commands commands[] = {{pwd, "pwd"},   {help, "help"},	 {cd, "cd"},
			       {echo, "echo"}, {clear, "clear"}, {env, "env"}};

	char user_input[BUFFER];

	bool running = true;

	while (running) {
		char path[BUFFER];

		if (get_current_directory(path, BUFFER) == 1) {
			fprintf(stderr, "\nFailed to get the current working "
					"directory.\n");
		}
		printf("%s> ", path);
		fflush(stdout);

		if (fgets(user_input, sizeof(user_input), stdin) == NULL) {
			continue;
		}

		user_input[strlen(user_input) - 1] = '\0';

		if (strlen(user_input) == 0) {
			continue;
		}

		// char delimiters[7] = {' ', '\0', '\n', '\t', '"', '\'', '&'};
		/* To be added later ^^^. */
		char **tokens = malloc(sizeof(char *) * BUFFER);

		if (tokens == NULL) {
			perror("malloc");
			free(tokens);
			tokens = '\0';
			continue;
		}

		bool found = false;

		if (strcmp("exit", user_input) == 0) {
			found = true;
			break;
		}

		const size_t ARGC = lexer(user_input, tokens);

		if (ARGC == 4097) {
			continue;
		}

		const size_t AMOUNT_OF_COMMANDS =
		    sizeof(commands) / sizeof(commands[0]);

		for (size_t i = 0; i < AMOUNT_OF_COMMANDS; i++) {
			if (strcmp(commands[i].command_name, tokens[0]) == 0) {
				commands[i].commands(ARGC, tokens);
				free(tokens);
				found = true;
				break;
			}
		}

		if (!found && launch(ARGC, tokens)) {
			free(tokens);
			found = true;
			continue;
		}

		if (!found) {
			fprintf(stderr,
				"%s: was not found as a command "
				"or executable. Type help for command list and "
				"double check spelling.\n",
				tokens[0]);
			free(tokens);
		}
	}
}
