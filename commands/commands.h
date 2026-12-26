#ifndef COMMANDS_H
#define COMMANDS_H

#include <stddef.h>

int pwd(size_t argc, char **argv);
int help(size_t argc, char **argv);
int cd(size_t argc, char **argv);
int echo(size_t argc, char **argv);
int clear(size_t argc, char **argv);
int env(size_t argc, char **argv);

#endif
