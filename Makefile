CC := gcc
CPPFLAGS := -Iinclude 
CFLAGS :=  -std=c23 -Wall -Wextra -Wpedantic -Wconversion -Wshadow
SRC := src/commands.c src/main.c src/parser.c src/token.c utils/getCurrentDir.c utils/prompt.c src/launchProgram/launch.c

.PHONY: all run clean help

ifeq ($(OS),Windows_NT)	
all: 
	if not exist bin mkdir bin	
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SRC) -o bin\outshell.exe

run:
	.\bin\outshell.exe

clean:
	del /Q .\bin\*
	
else
all:
	mkdir -p bin 
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SRC) -o bin/outshell
	
run:
	./bin/outshell

clean:
	rm -rf ./bin/*
endif

help:
	@echo Available Rules:
	@echo all:   Compile outshell. Usage: "make" or "make all"
	@echo run:   Run outshell. Usage: "make run"
	@echo clean: Remove ./bin/*. Usage: "make clean"
