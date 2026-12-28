CC := gcc
CPPFLAGS := -Iinclude -I.

CFLAGS :=  -std=gnu23 
WARNINGS := -Wall -Wextra -Wpedantic -Wconversion -Wshadow

BIN_DIR := bin

ifeq ($(OS),Windows_NT)
SRC := $(shell powershell -NoProfile -Command "Get-ChildItem -Recurse -File -Filter '*.c' | Where-Object { $$_.FullName -notlike '*\$(BIN_DIR)\*' } | ForEach-Object { $$_.FullName.Substring((Get-Location).Path.Length + 1).Replace('\','/') }")
else
SRC := $(shell find . -type f -name "*.c" -not -path "./$(BIN_DIR)/*")
endif

OBJ := $(patsubst %.c,$(BIN_DIR)/%.o,$(SRC))

OUTSHELL := outshell

.PHONY: all run clean help d format outshell


ifeq ($(OS),Windows_NT)	
all: clean format compile run

compile: $(OUTSHELL) 
$(BIN_DIR)/%.o: %.c
	@if not exist $(@D) mkdir $(@D)
	@if not exist bin mkdir bin	
	@$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(OUTSHELL): $(OBJ)
	@$(CC) $(OBJ) -o $(BIN_DIR)/$@

# It would be quite annoying to type out develop each time I have to
# recompile outshell for development purposes. Therefore, I named it d.
d: $(SRC)
	@if not exist $(@D) mkdir $(@D)
	@if not exist bin mkdir bin	
	@$(CC) -O0 $(CPPFLAGS) $(CFLAGS) $(WARNINGS) $(SRC) -o $(BIN_DIR)\$(OUTSHELL) 
run:
	@.\$(BIN_DIR)\$(OUTSHELL)

clean:
	@del /Q .\bin\*

format:
	@for /r . %%f in (*.c) do clang-format -i %%f

else
all: clean format compile run

compile:
$(BIN_DIR)/%.o: %.c
	@mkdir -p $(@D)
	@mkdir -p bin
	@$(CC) $(CPPFLAGS) $(CFLAGS) $(WARNINGS) -c $< -o $@

$(OUTSHELL): $(OBJ)
	@$(CC) $(OBJ) -o $(BIN)/$@


d: $(SRC)
	@mkdir -p $(@D)
	@mkdir -p bin
	@$(CC) -O0 $(CPPFLAGS) $(CFLAGS) $(WARNINGS) $(SRC) -o $(BIN_DIR)/$(OUTSHELL) 

run:
	@./$(BIN_DIR)/$(OUTSHELL)

clean:
	@rm -rf ./bin/*

format:
	@find . -type f -name "*.c" -exec clang-format -i {} + 

endif

help:
	@echo all:		Run all rules that are needed to compile and run outshell.	Usage: make
	@echo compile:   	Compile outshell for regular use. 				Usage: make outshell 
	@echo d:     		Compile outshell for development purposes. 			Usage: make d
	@echo run:   		Run outshell. 							Usage: make run
	@echo clean: 		Remove build files.						Usage: make clean
	@echo format:		Format outshell.						Usage: make format 
