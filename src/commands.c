#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <commands.h>
#include <token.h>
#include <utils/getCurrentDir.h>
#include <utils/prompt.h>

#ifdef _WIN32
#include <processenv.h>
#include <windows.h>
#else
#include <unistd.h>
#endif

#define BUFFER 4096

int
pwd(int argc, char **argv)
{
	char buf[BUFFER];

	if (argc == 1) {
		getCurrentDir(buf, BUFFER);
		printf("\nPath \n%s\n", buf);
		return 0;
	} else if (argc > 1 && strcmp(argv[1], "--help") == 0) {
		printf("Print the current working directory you're in.\n"
		       "\tFlags:\n\t\t --help: Help for command: 'pwd'\n"
		       "Usage: 'pwd'\n");
		return 0;
	} else {
		printf("\033[31mFlag: '%s' was not found. 'pwd --help' for "
		       "guide on how to use pwd\n\033[0m",
		       argv[1]);
		return 0;
	}
	return 0;
}

int
help(int argc, char **argv)
{
	printf("\npwd    Print the current direcory you're in.\n"
	       "\tFlags:\n\t\t--help: help for command: 'pwd'.\n"
	       "exit   Exit outshell.\n"
	       "help   outshell's help guide.\n"
	       "cd     Change directory.\n"
	       "echo   Print to console.\n"
	       "clear  Clear the console.\n"
	       "env    Set, and list environment variables.\n"
	       "\tFlags:\n\t\t--ls: List all environment variables.\n"
	       "\tSyntax:\n\t\tenv <name> <value>. Do not use '=' to asign "
	       "values.\n"
	       "about  What outshell is.\n");
	return 0;
}

int
cd(int argc, char **argv)
{
#ifdef _WIN32
	if (argc == 1) {
		fprintf(stderr,
			"\033[31mPlease enter a file or directory.\033[0m\n");
		return 1;
	} else if (SetCurrentDirectoryA(argv[1])) {
		return 0;
	} else {
		fprintf(stderr, "\033[31mNo such directory or file. Try "
				"absoloute path.\033[0m\n");
		return 1;
	}
#else

	if (argc == 1) {
		fprintf(stderr,
			"\033[31mPlease enter a file or directory.\033[0m\n");
		return -1;
	} else if (chdir(argv[1]) == 0) {
		return 0;
	} else {
		fprintf(stderr, "\033[31mNo such directory or file. Try "
				"absoloute path.\033[0m");
		return -1;
	}

#endif
}

int
echo(int argc, char **argv)
{
	for (int i = 1; i < argc; i++) {
		printf("%s", argv[i]);
	}
	return 0;
}

int
clear(int argc, char **argv)
{
#ifdef _WIN32
	system("cls");

	return 0;
#else
	system("clear");

	return 0;
#endif
}

int
setEnv(int argc, char **argv)
{
#ifdef _WIN32
	if (argv[1] == NULL) {
		fprintf(stderr, "\033[31mPlease enter a environment variable "
				"with a name and value.\nSyntax: env <name> "
				"<value>\033[0m\n"
				"Note: Make sure not to use = "
				"to assign a env var.\n");
		return 1;
	}	
	if (argc == 2 && strcmp(argv[1], "--ls") == 0) {
		char *allEnvVars = GetEnvironmentStringsA();

		if (allEnvVars == NULL) {
			fprintf(stderr, "GetEnvironmentStrings failed.\n");
			return 1;
		}

		char *envVars = allEnvVars;

		while (*envVars) {
			printf("%s\n", envVars);
			envVars += strlen(envVars) + 1;
		}

		FreeEnvironmentStringsA(allEnvVars);
	}

	if (strcmp(argv[1], "--ls") == 1 &&
	    SetEnvironmentVariable(argv[1], argv[2])) {
		return 0;
	}
#else
	if (setenv(argv[1], argv[2], 1) == 0) {
		return 0;
	} else {
		fprintf(stderr, "\033[31mPlease enter a environment variable "
				"with a name and value.\nSyntax: env <name> "
				"<value>\033[0m\n"
				"Note: Make sure not to use = "
				"to assign a env var.\n");
		return -1;
	}
#endif
	return 0;
}

int
about(int argc, char **argv)
{
	if (argc > 1) {
		fprintf(stderr,
			"\033[31mThis command takes no arguments.\033[0m\n");
		return 1;
	}

	printf("outshell is a free and open-source shell that is avaiable for "
	       "both windows and unix based operating systems. It is under the "
	       "MIT license.\nCopyright someVeryCoolProgrammer 2026 "
	       "-.\nRepository: "
	       "https://github.com/someVeryCoolProgrammer/outshell\n");
	return 0;
}
