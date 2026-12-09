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

		if (fgets(userInput, sizeof(userInput), stdin) == NULL) {
			continue;
		} else {
			userInput[strlen(userInput) - 1] = '\0';
		}
		
		if(strlen(userInput) == 0) {
			continue;
		}

		int argc = token(userInput, tokens);

		bool found = false;

		if (strcmp("exit", userInput) == 0) {
			found = true;
			running = false;
		}

		for (int i = 0; i < sizeofCmds; i++) {
			if (strcmp(cmds[i].commandName, tokens[0]) == 0) {
				cmds[i].commands(argc, tokens);
				found = true;
			}
			continue;	
		}
		
		if (launch(argc, tokens)) {
			found = true;
		}

		if (!found) {
			fprintf(stderr,
				"\033[31m%s: was not found as a command or executable. Type: help for "
				"command list. Double check spelling.\033[0m\n",
				tokens[0]);
		}
	}
}
