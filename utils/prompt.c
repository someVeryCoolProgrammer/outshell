#include <stdio.h>
#include <utils/getCurrentDir.h>
#include <utils/prompt.h>

int
prompt(void)
{
	const long unsigned int BUFFER = 4096;

	char path[BUFFER];

	if (getCurrentDir(path, BUFFER) == 1) {
		fprintf(stderr, "\n\033[31mFailed to get the current working "
				"directory\033[0m\n");
		return 1;
	}

	printf("\n%s\n> ", path);
	fflush(stdout);

	return 0;
}
