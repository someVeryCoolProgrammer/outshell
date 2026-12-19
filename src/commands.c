#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <commands.h>
#include <lexer.h>
#include <utils/getCurrentDir.h>
#include <utils/prompt.h>

#ifdef _WIN32
#include <processenv.h>
#include <windows.h>
#else
#include <unistd.h>
#endif

int
pwd(int argc, char **argv)
{
	char path[BUFFER];

	const long unsigned int MAXPATHSIZE = 4096;

	if (getCurrentDir(path, MAXPATHSIZE) == 1) {
		fprintf(stderr, "\033[31mFailed to get current directory. Try "
				"restarting outshell.\033[0m\n");
		return 1;
	}
	printf("\nPath:\n\t%s\n", path);

	return 0;
}

int
help(int argc, char **argv)
{
	printf("\npwd    Print the current direcory you're in.\n"
	       "exit   Exit outshell.\n"
	       "help   outshell's help guide.\n"
	       "cd     Change directory.\n"
	       "echo   Print to console.\n"
	       "clear  Clear the console.\n"
	       "env    Set, list, and delete environment variables.\n\t\t\tenv "
	       "<name> = <value>"
	       "\tFlags:\n\t\t--ls: List all environment variables.\n\t\t\t "
	       "env --ls"
	       "\n\t\t --delete: List all environment variables.\n\t\t\tenv "
	       "<environmen variable name>");
	return 0;
}

int
cd(int argc, char **argv)
{
#ifdef _WIN32
	if (argc == 1) {
		return 0;
	}

	if (SetCurrentDirectoryA(argv[1]) != 0) {
		return 0;
	}

	fprintf(stderr,
		"\033[31m%s: No such directory. Try "
		"absoloute path and check spelling.\033[0m\n",
		argv[1]);
	return 1;
#else

	if (argc == 1) {
		return 0;
	}

	if (chdir(argv[1]) == 0) {
		return 0;
	}

	fprintf(stderr,
		"\033[31m%s: No such directory. Try "
		"absoloute path.\033[0m",
		argv[1]);
	return 1;
#endif
}

int
echo(int argc, char **argv)
{
	for (int i = 1; i < argc; i++) {
		// i starts at 1 to avoid printing echo
		// There is no \n here to avoid words being printed on new lines
		// instead of one.
		printf("%s ", argv[i]);
	}
	printf("\n");

	return 0;
}

int
clear(int argc, char **argv)
{
/* TODO:
 *	Add a way to clean the screen without relying on an external shell.
 * */
#ifdef _WIN32
	system("cls");

	return 0;
#else
	system("clear");

	return 0;
#endif
}

int
env(int argc, char **argv)
{
#ifdef _WIN32
	if (argc == 1) {
		fprintf(
		    stderr,
		    "\033[31mPlease enter a environment variable "
		    "with a name and value, or flags.\nSyntax: env <name> = "
		    "<value> or flags. Type help for more "
		    "information.\033[0m\n");
		return 1;
	}

	if (strcmp(argv[1], "--ls") == 0) {
		char *allEnvVars = GetEnvironmentStringsA();

		if (allEnvVars == NULL) {
			fprintf(stderr, "\033[31mGetEnvironmentStrings "
					"function failed.\033[0m\n");
			return 1;
		}

		char *envVars = allEnvVars;

		while (*envVars) {
			printf("%s\n", envVars);
			envVars += strlen(envVars) + 1;
		}
		FreeEnvironmentStringsA(allEnvVars);

		return 0;
	} else if (strcmp(argv[1], "--delete") == 0 &&
		   SetEnvironmentVariableA(argv[2], NULL) != 0) {
		if (argc < 3) {
			fprintf(stderr, "\033[31mPlease enter an environment "
					"variable to delete: "
					"\033[0m\n");
			return 1;
		}
		printf("%s: Environment Variable Removed successfully\n",
		       argv[2]);
		return 0;
	}

	if (argc < 3 && SetEnvironmentVariable(argv[1], argv[3]) != 0) {
		return 0;
	}

	fprintf(stderr, "\033[31mSetEnvironmentVariable function failed. "
			"Please check that you have provided 3 "
			"arguments.\nSyntax:\n\tenv <name> = <value>\033[0m\n");
	return 1;
#else
	extern char **environ;

	if (argc == 1) {
		fprintf(
		    stderr,
		    "\033[31mPlease enter a environment variable "
		    "with a name and value, or flags.\nSyntax: env <name> = "
		    "<value> or flags. Type help for more "
		    "information.\033[0m\n");
		return 1;
	}

	if (strcmp(argv[1], "--ls") == 0) {

		for (char **env = environ; *env; env++) {
			printf("%s\n", *env);
		}

		return 0;
	} else if (unsetenv(argv[2]) == 0 && strcmp(argv[1], "--delete") == 0) {
		if (unsetenv(argv[2]) == -1) {
			printf(
			    "%s: Environment Variable Removed successfully\n",
			    argv[2]);
			return 0;
		}
		fprintf(stderr, "unsetenv function failed. Remove '=' "
				"character if included.\n");
		return 1;

		if (argc < 3 && setenv(argv[1], argv[3], 1) == 0) {
			return 0;
		}

		fprintf(stderr,
			"\033[31msetenv function failed. "
			"Please check that you have provided 3 "
			"arguments.\nSyntax:\n\tenv <name> = <value>\033[0m\n");
		return 1;
#endif
	return 0;
}
