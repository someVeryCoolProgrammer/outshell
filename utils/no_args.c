#include <stdio.h>

#include <utils/no_args.h>

void invalid_argument(int argc, char **argv) {
	fprintf(stderr, "Command: %s takes no command line arguments. Type help to see which commands take command line arguments and which ones don't.\n", argv[0]); 

	for(int i = 1; i < argc; i++) {
		fprintf(stderr, "Argument: %d) %s: was not found\n", i, argv[i]);
	}
}
