#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include <commands.h>
#include <launchProgram/launch.h>
#include <lexer.h>
#include <parser.h>
#include <utils/prompt.h>

void
parser(void)
{
	Commands commands[] = {{pwd, "pwd"},   {help, "help"},	 {cd, "cd"},
			       {echo, "echo"}, {clear, "clear"}, {env, "env"}};

	char *lexemes[BUFFER];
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

		const int AMOUNTOFLEXEMES = lexer(userInput, lexemes);
		const int AMOUNTOFCOMMANDS =
		    sizeof(commands) / sizeof(commands[0]);

		bool found = false;

		if (strcmp("exit", userInput) == 0) {
			found = true;
			break;
		}

		for (int i = 0; i < AMOUNTOFCOMMANDS; i++) {
			if (strcmp(commands[i].commandName, lexemes[0]) == 0) {
				commands[i].commands(AMOUNTOFLEXEMES, lexemes);
				found = true;
				break;
			}
		}

		if (!found && launch(AMOUNTOFLEXEMES, lexemes)) {
			found = true;
		}

		if (!found) {
			fprintf(stderr,
				"\033[31m%s: was not found as a command, "
				"or executable. Type help for command list and "
				"double check spelling.\033[0m\n",
				lexemes[0]);
		}
	}
}
