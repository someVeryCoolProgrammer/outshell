CC = gcc
CPPFLAGS = -Iinclude
CFLAGS = -Wall -Wextra -Wpedantic -Wconversion -Wshadow
LDFLAGS =
LDLIBS =

SRC = src/commands.c src/main.c src/parser.c src/token.c utils/getCurrentDir.c utils/prompt.c src/launchProgram/launch.c
OBJECTS = $(addprefix bin/,$(notdir $(SRC:.c=.o)))
DEPS = $(OBJECTS:.o=.d)

.PHONY: w u rw ru cleanW cleanU

w: bin/outshell.exe

u: bin/outshell

bin/outshell.exe: $(OBJECTS)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

bin/outshell: $(OBJECTS)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(foreach source,$(SRC),$(eval $(addprefix bin/,$(notdir $(source:.c=.o))): $(source)))

bin/%.o:
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -MF bin/$*.d -c $< -o $@

rw: bin/outshell.exe
	./bin/outshell.exe

ru: bin/outshell
	./bin/outshell

cleanW:
	$(RM) bin/outshell.exe $(OBJECTS) $(DEPS)

cleanU:
	$(RM) bin/outshell $(OBJECTS) $(DEPS)

-include $(DEPS)
