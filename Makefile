CC := gcc
CPPFLAGS := -Iinclude -I.
CFLAGS :=  -std=c23 -Wall -Wextra -Wpedantic -Wconversion -Wshadow

SRC := outshell/main.c commands/commands.c \
       process_user_input/parser.c process_user_input/lexer.c \
       utils/get_current_directory.c launch_program/launch.c \
       utils/no_args.c

CFLAGS :=  -std=gnu23 
WARNINGS := -Wall -Wextra -Wpedantic -Wconversion -Wshadow

.PHONY: all run clean help d format

ifeq ($(OS),Windows_NT)	
all: 
	@if not exist bin mkdir bin	
	@$(CC) -O3 $(SRC) $(CPPFLAGS) $(CFLAGS) -o .\bin\outshell.exe

# It would be quite annoying to type out develop each time I have to
# recompile outshell for development purposes. Therefore, I named it d.
d:
	@if not exist bin mkdir bin	
	@$(CC) -O0 $(SRC) $(CPPFLAGS) $(WARNINGS) $(CFLAGS) -o .\bin\outshell.exe
run:
	@.\bin\outshell.exe
clean:
	@del /Q .\bin\*

format:
	@for /r . %%f in (*.c) do clang-format -i %%f

else
all:
	@mkdir -p bin 
	@$(CC) -O3 $(SRC) $(CPPFLAGS) $(CFLAGS) -o ./bin/outshell
d:
	@mkdir -p bin
	@$(CC) -O0 $(SRC) $(CPPFLAGS) $(WARNINGS) $(CFLAGS) -o ./bin/outshell
run:
	@./bin/outshell

clean:
	@rm -rf ./bin/*

format:
	@find . -type f -name "*.c" -exec clang-format -i {} + 

endif

help:
	@echo all:   	Compile outshell for regular use. 		Usage: make
	@echo d:     	Compile outshell for development purposes. 	Usage: make d
	@echo run:   	Run outshell. 					Usage: make run
	@echo clean: 	Remove build files.				Usage: make clean
	@echo format:	Format outshell.				Usage: make format 
