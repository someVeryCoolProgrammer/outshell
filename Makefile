CC = gcc
CPPFLAGS ?= -Iinclude
CFLAGS ?= -Wall -Wextra -Wpedantic -Wconversion -Wshadow
LDFLAGS ?=
LDLIBS ?=

SRC := src/commands.c src/main.c src/parser.c src/token.c utils/getCurrentDir.c utils/prompt.c src/launchProgram/launch.c

W_OBJ_DIR := bin/obj/windows
U_OBJ_DIR := bin/obj/unix

W_OBJECTS := $(patsubst %.c,$(W_OBJ_DIR)/%.o,$(SRC))
U_OBJECTS := $(patsubst %.c,$(U_OBJ_DIR)/%.o,$(SRC))
DEPS := $(W_OBJECTS:.o=.d) $(U_OBJECTS:.o=.d)

.PHONY: w u rw ru cleanW cleanU

w: bin/outshell.exe

u: bin/outshell

bin/outshell.exe: $(W_OBJECTS)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

bin/outshell: $(U_OBJECTS)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(W_OBJ_DIR)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(U_OBJ_DIR)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

rw: bin/outshell.exe
	./bin/outshell.exe

ru: bin/outshell
	./bin/outshell

cleanW:
	$(RM) -r bin/outshell.exe $(W_OBJ_DIR)

cleanU:
	$(RM) -r bin/outshell $(U_OBJ_DIR)

-include $(DEPS)
