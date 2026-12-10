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


	commands cmds[] = {{pwd, "pwd"},   {help, "help"},   {cd, "cd"},
			   {echo, "echo"}, {clear, "clear"}, {env, "env"}};

	char *tokens[BUFFER];
	char userInput[BUFFER];

	int sizeofCmds = sizeof(cmds) / sizeof(cmds[0]);

	bool running = true;
	
	while (running) {
		prompt();

		if (fgets(userInput, sizeof(userInput), stdin) == NULL) {
			continue;
		}

		userInput[strlen(userInput) - 1] = '\0';

		if (strlen(userInput) == 0) {
			continue;
		} else if (strlen(userInput) > BUFFER) {
			fprintf(stderr, "\033[0mYour input was too long and "
					"was not executed. Please make it less "
					"than 4096 characters.\033[0m\n");
		}

		int argc = token(userInput, tokens);

		bool found = false;

		if (strcmp("exit", userInput) == 0) {
			break;
		}

		for (int i = 0; i < sizeofCmds; i++) {
			if (strcmp(cmds[i].commandName, tokens[0]) == 0) {
				cmds[i].commands(argc, tokens);
				found = true;
			}
		}

		if (launch(argc, tokens)) {
			continue;
		}
		
		if (!found) {
			fprintf(stderr,
				"\033[31m%s: was not found as a command or "
				"executable. Type: help for "
				"command list and/or double check "
				"spelling.\033[0m\n",
				tokens[0]);
		}
	}
}
