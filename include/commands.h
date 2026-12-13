#ifndef COMMANDS_H
#define COMMANDS_H

#define BUFFER 4096

int pwd (int argc, char **argv);
int help (int argc, char **argv);
int cd (int argc, char **argv);
int echo (int argc, char **argv);
int clear (int argc, char **argv);
int env (int argc, char **argv);

#endif
