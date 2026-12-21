#include <stdio.h>
#include <utils/buffer_size.h>
#include <utils/get_current_dir.h>
#include <utils/prompt.h>

int
prompt(void)
{
	char path[BUFFER];

	if (get_current_dir(path, BUFFER) == 1) {
		fprintf(stderr, "\nFailed to get the current working "
				"directory\n");
		return 1;
	}

	printf("\n%s\n> ", path);
	fflush(stdout);

	return 0;
}
