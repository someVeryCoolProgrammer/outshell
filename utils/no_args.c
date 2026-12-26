#include <stdio.h>

#include <utils/no_args.h>

void
invalid_argument(size_t argc, char **argv)
{
	fprintf(stderr,
		"Command: %s takes no command line arguments. Type help to see "
		"which commands take command line arguments and which ones "
		"don't.\n",
		argv[0]);

	for (size_t i = 1; i < argc; i++) {
		fprintf(stderr, "Argument: %zu) %s: was not found\n", i,
			argv[i]);
	}
}
