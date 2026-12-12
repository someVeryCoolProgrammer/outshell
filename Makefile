CC := gcc
CPPFLAGS := -Iinclude 
CFLAGS :=  -std=c23 -Wall -Wextra -Wpedantic -Wconversion -Wshadow
SRC := src/commands.c src/main.c src/parser.c src/token.c utils/getCurrentDir.c utils/prompt.c src/launchProgram/launch.c

.PHONY: all run clean help d

ifeq ($(OS),Windows_NT)	
all: 
	@if not exist bin mkdir bin	
	
	@echo Compiling outshell...	
	@$(CC) -O3 $(SRC) $(CPPFLAGS) -o .\bin\outshell.exe
	@echo Compilation done! Type: "make run" to run outshell

# d stands for develop. It would be quite annoying to type out develop each time I want to compile outshell 
d:
	@if not exist bin mkdir bin	
	
	@echo Compiling...
	@$(CC) -O3 $(SRC) $(CPPFLAGS) $(CFLAGS) -o .\bin\outshell.exe
	@echo Compilation done!
run:
	@.\bin\outshell.exe

clean:
	@del /Q .\bin\*
	@echo Deleted bin/*	

else
all:
	@mkdir -p bin 
	
	@echo Compiling...
	@$(CC) -O3 $(SRC) -o -03 ./bin/outshell
	@echo Compilation done!
d:
	@mkdir -p bin
	
	@echo Compiling...
	@$(CC) -O3 $(SRC) $(CPPFLAGS) $(CFLAGS) -o ./bin/outshell
	@echo Compilation done!
run:
	@./bin/outshell

clean:
	rm -rf ./bin/*
	@echo Deleted bin/*	
endif

help:
	@echo Available Rules:
	@echo all:   Compile outshell when using it. Usage: "make" or "make all"
	@echo d:     Compile outshell when developing it.
	@echo run:   Run outshell. Usage: "make run"
	@echo clean: Remove ./bin/*. Usage: "make clean"
