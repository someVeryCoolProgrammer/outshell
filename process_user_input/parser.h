#ifndef PARSER_H
#define PARSER_H


typedef struct
{
	int(*commands)(int argc, char **argv);
	const char *command_name;
} Commands;

void parser(void);

#endif
