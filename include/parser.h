#ifndef PARSER_H
#define PARSER_H

#define BUFFER 4096 

typedef struct
{
	int (*commands)(int argc, char **argv);
	const char *commandName;
} Commands;

void parser (void);

#endif
