CC := gcc

CPPFLAGS := -Iinclude -I.
CFLAGS := -std=gnu23

BIN_DIR := bin
OUTSHELL := $(BIN_DIR)/outshell

ifeq ($(OS),Windows_NT)
# Contain "./"<path> in path. SRC removes it. This also applies to RAW_SRC for Unix.
RAW_SRC := $(shell powershell -NoProfile -Command "Get-ChildItem -Recurse -File -Filter '*.c' | Where-Object { $$_.FullName -notlike '*\$(BIN_DIR)\*' } | ForEach-Object { $$_.FullName.Substring((Get-Location).Path.Length + 1).Replace('\','/') }")

MKDIR_OBJ = powershell -NoProfile -Command "New-Item -ItemType Directory -Force -Path $(@D) | Out-Null"
MKDIR_BIN = powershell -NoProfile -Command "New-Item -ItemType Directory -Force -Path $(BIN_DIR) | Out-Null"
CLEAN = powershell -NoProfile -Command "Remove-Item -Recurse -Force $(BIN_DIR)/*"
FORMAT = powershell -NoProfile -Command "Get-ChildItem -Recurse -File -Filter '*.c' | Where-Object { $$_.FullName -notlike '*\$(BIN_DIR)\*' } | ForEach-Object { clang-format -i $$_.FullName }"

else
RAW_SRC := $(shell find . -type f -name "*.c" -not -path "./$(BIN_DIR)/*") 

MKDIR_OBJ = mkdir -p $(@D)
MKDIR_BIN = mkdir -p $(BIN_DIR)
CLEAN = rm -rf $(BIN_DIR)/*
FORMAT = find . -type f -name "*.c" -not -path ./$(BIN_DIR)/* -not -path ./.git/* -exec clang-format -i {} +

endif

SRC := $(patsubst ./%,%,$(RAW_SRC))
OBJ := $(patsubst %.c,$(BIN_DIR)/obj/%.o,$(SRC))

.PHONY: all compile run clean format help

all: clean compile run 

compile: $(OUTSHELL)

$(BIN_DIR)/obj/%.o: %.c
	@$(MKDIR_OBJ)
	@$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(OUTSHELL): $(OBJ)
	@$(MKDIR_BIN)
	@$(CC) $(OBJ) -o $@

run: $(OUTSHELL)
	@./bin/outshell

clean:
	@$(CLEAN)

format:
	@$(FORMAT)

help:
	@echo all: 	Format, compile and run outshell.
	@echo compile: 	Compile outshell.
	@echo run: 	Run outshell.
	@echo clean: 	Remove build files.
	@echo format: 	Format source files.
