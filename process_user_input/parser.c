#include <stdbool.h>
#include <utils/buffer_size.h>
#include <stdio.h>
#include <string.h>

#include <commands/commands.h>
#include <launch_program/launch.h>
#include "lexer.h"
#include "parser.h"
#include <utils/prompt.h>

void
parser(void)
{
	Commands commands[] = {{pwd, "pwd"},   {help, "help"},	 {cd, "cd"},
			       {echo, "echo"}, {clear, "clear"}, {env, "env"}};

	char *lexemes[BUFFER];
	char user_input[BUFFER];

	bool running = true;

	while(running) {
		prompt();

		if(fgets(user_input, sizeof(user_input), stdin) == NULL) {
			continue;
		}

		user_input[strlen(user_input) - 1] = '\0';

		if(strlen(user_input) == 0) {
			continue;
		}

		const int AMOUNT_OF_LEXEMES = lexer(user_input, lexemes);
		const int AMOUNT_OF_COMMANDS =
		    sizeof(commands) / sizeof(commands[0]);

		bool found = false;

		if(strcmp("exit", user_input) == 0) {
			found = true;
			break;
		}

		for(int i = 0; i < AMOUNT_OF_COMMANDS; i++) {
			if(strcmp(commands[i].command_name, lexemes[0]) == 0) {
				commands[i].commands(AMOUNT_OF_LEXEMES, lexemes);
				found = true;
				break;
			}
		}
		
		if(!found && launch(AMOUNT_OF_LEXEMES, lexemes)) {
			found = true;
			continue;	
		}

		if(!found) {
			fprintf(stderr,
				"%s: was not found as a command "
				"or executable. Type help for command list and "
				"double check spelling.\n",
				lexemes[0]);
		}
	}
}
