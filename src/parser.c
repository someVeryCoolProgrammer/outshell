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
} Commands;

void
parser(void)
{
	Commands commands[] = {{pwd, "pwd"},   {help, "help"},	 {cd, "cd"},
			       {echo, "echo"}, {clear, "clear"}, {env, "env"}};

	const int BUFFER = 4096;

	char *tokens[BUFFER];
	char userInput[BUFFER];

	bool running = true;

	while (running) {
		prompt();

		if (fgets(userInput, sizeof(userInput), stdin) == NULL) {
			continue;
		}

		userInput[strlen(userInput) - 1] = '\0';

		if (strlen(userInput) == 0) {
			continue;
		}

		const int AMOUNTOFTOKENS = token(userInput, tokens);
		const int AMOUNTOFCOMMANDS =
		    sizeof(commands) / sizeof(commands[0]);

		bool found = false;

		if (strcmp("exit", userInput) == 0) {
			found = true;
			break;
		}

		for (int i = 0; i < AMOUNTOFCOMMANDS; i++) {
			if (strcmp(commands[i].commandName, tokens[0]) == 0) {
				commands[i].commands(AMOUNTOFTOKENS, tokens);
				found = true;
				break;
			}
		}

		if (!found && launch(AMOUNTOFTOKENS, tokens)) {
			found = true;
		}

		if (!found) {
			fprintf(stderr,
				"\033[31m%s: was not found as a command, "
				"or executable. Type help for command list and "
				"double check spelling.\033[0m\n",
				tokens[0]);
		}
	}
}
