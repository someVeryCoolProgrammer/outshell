#ifndef PARSER_H
#define PARSER_H

#include <stddef.h>

typedef struct {
	int(*commands)(size_t argc, char **argv);
	const char *command_name;
} Commands;

void parser(void);

#endif
