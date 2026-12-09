#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include <commands.h>
#include <launchProgram/launch.h>
#include <parser.h>
#include <token.h>
#include <utils/prompt.h>

typedef struct
{
	int (*commands)(int argc, char **argv);
	const char *commandName;
} commands;

#define BUFFER 4096

void
parser(void)
{
	/* Reads user input and acts according to what user input is. */

	char userInput[BUFFER];

	commands cmds[] = {{pwd, "pwd"},   {help, "help"},   {cd, "cd"},
			   {echo, "echo"}, {clear, "clear"}, {env, "env"}};

	int sizeofCmds = sizeof(cmds) / sizeof(cmds[0]);

	bool running = true;

	char *tokens[BUFFER];

	while (running) {
		prompt();

		fgets(userInput, sizeof(userInput), stdin);
		userInput[strlen(userInput) - 1] = '\0';

		if (sizeof(userInput) > 4096) {
			fprintf(stderr, "\033[31mUser input cannot excede a "
					"length of 4096 characters.\033[0m\n");
			continue;
		}
		int amountOfTokens = token(userInput, tokens);

		bool found = false;

		if (strcmp("exit", userInput) == 0) {
			found = true;
			running = false;
		}

		for (int i = 0; i < sizeofCmds; i++) {
			if (strcmp(cmds[i].commandName, tokens[0]) == 0) {
				cmds[i].commands(amountOfTokens, tokens);
				found = true;
			}
		}

		if (found) {
			continue;
		}

		if (launch(amountOfTokens, tokens)) {
			found = true;
		}

		if (!found) {
			fprintf(stderr,
				"\033[31m'%s': was not found. Type: 'help' for "
				"command list.\033[0m\n",
				tokens[0]);
		}
	}
}
