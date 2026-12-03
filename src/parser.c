#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "commands.h"
#include "launchProgram/launch.h"
#include "parser.h"
#include "token.h"
#include "utils/prompt.h"

typedef struct
{
	const char *commandName;
	int (*commands)(int argc, char **argv);
} commands;

#define BUFFER 4096
#define TOKENIZED_USER_INPUT_MAX_LENGTH 1024

void
parser(void)
{
	/* Reads user input for commands, and calls commands based on user
	 * input. */

	char userInput[BUFFER];

	commands cmds[] = {{"pwd", pwd},    {"help", help},   {"cd", cd},
			   {"echo", echo},  {"clear", clear}, {"env", setEnv},
			   {"about", about}};

	int sizeofCmds = sizeof(cmds) / sizeof(cmds[0]);

	bool isRunning = true;

	char *tokens[TOKENIZED_USER_INPUT_MAX_LENGTH];

	while (isRunning) {
		prompt();

		fgets(userInput, sizeof(userInput), stdin);
		userInput[strlen(userInput) - 1] = '\0';
<<<<<<< Updated upstream

		if (sizeof(userInput) > 4096) {
			fprintf(stderr, "\033[31mUser input cannot excede a "
					"length of 4096 characters.\033[0m\n");
			continue;
=======
		
		if(sizeof(userInput) > 4096) {
				fprintf(stderr, "\033[31mUser input cannot excede a length of 4096 characters.\033[0m\n");
				continue;
>>>>>>> Stashed changes
		}
		int amountOfTokens = token(userInput, tokens);

		bool isFound = false;

		if (strcmp("exit", userInput) == 0) {
			isFound = true;
			isRunning = false;
		}

		for (int i = 0; i < sizeofCmds; i++) {
			if (strcmp(cmds[i].commandName, tokens[0]) == 0) {
				cmds[i].commands(amountOfTokens, tokens);
				isFound = true;
			}
		}

		if (isFound) {
			continue;
		} else if (launch(amountOfTokens, tokens)) {
			isFound = true;
		}

		if (isFound == false) {
			fprintf(stderr,
				"\033[31m'%s' was not found. Type: 'help' for "
				"command list.\033[0m\n",
				tokens[0]);
		}
	}
}
