# 28/12/'26 2.0.0

### Rename

- `exit` ---> `quit`.

### Remove

- Removed the `quit` function.
- Removed the welcome message.
- Removed `echo`'s `scanf`.
- Replaced `strtok()` with a tokenizer capable of handling shell syntax.

# Add

- Added command line arguments to all commands.
- Switched from `scanf` to `fgets`.
- Added user-input tokenization.
- Removed all magic numbers.
- Added warnings for invalid commands.
- Improved documentation.
- Improved help messages.
- Added `.clang-format`.
- Improved the Makefile by abstracting away internal build details from what users see.

# 19/12/'26 1.0.23

### Fixed Bugs:
- Environment variable bugs on both windows and unix-like operating systems.

# 19/12/'26 1.0.22

### Fixed Bugs
- Fixed Unix errors from Makefile.
- Fixed Unix error for launching programs.
- Fixed built ins attempted to be launched.
- Validate args in function env(). 
- Handle environment variables API failures.
- Fixed pwd() continuing after an error.

# 15/12/'26 1.0.21

### Fixed Bugs
- Removed missing return statement from env --delete (Unix-like operating systems).
- Added print statement to env --delete (Windows).
- Added newline characters to print statements that did not already have them.
- Fixed return-value check for env --delete (Windows).

# 15/12/'26 1.0.20

### Fixed Bugs:
- Fixed programs not launching after being launched the first time.
- Invalid user input was not getting flagged.
- Unix-like operating systems can now launch programs.

# 13/12/'26 1.0.19

### Fixed Bugs:
- Fixed formatting for the help command.

# 12/12/'26 1.0.18

### Fixed Bugs:
- Windows program launching. 

# 12/12/'26 1.0.17

### Fixed Bugs:
- Fixed target for compilation on unix.
- Fixed for-loop syntax for command env --ls unix. 

# 12/12/'26 1.0.16

### Fixed Bugs:
- Removed cleanW and cleanU from .PHONY in Makefile. 
- Added return statements for env --ls on both unix and windows. 
- Added a space so echo commands formats user input properly. 
- Fixed env --ls for unix. 

# 10/12/'26 1.0.15

### Fixed bugs:
- Added check to see if user input is more than buffer size.
- Added missing brace for setting an environment variable windows. 
- Handle edge case where program was not able to launch.

# 8/12/'26 1.0.14

Fixed bugs:
- Added ');' to a printf statement that didn't have it.
- Removed command about completely.

# 3/12/'26 1.0.13

Fixed bug:
- Forgot to check if return value is 0 in unix implementation of cd command.

# 1/12/'26 1.0.12

Fixed bugs:
- Removed ' as a delim.
- Handled eof

# 30/11/'26 1.0.11

Fixed bug:
- Help command launching PowerShell's help guide. 

# 29/11/'26 1.0.10

Fixed bug:
- Programs being called twice when ran.

# 28/11/'26 1.0.9

Fixed bugs:
- Color leak when executable is not found
- Normal commands not executing

# 21/11/'26 1.0.8

- Fixed outshell not compiling on Unix-like operating systems.

# 16/11/'26 1.0.7

Fixed bugs:
-  Local lexemes array
-  User input being printed

# 13/11/'26 (Bug Fix)

- Seg fault in echo and cd
- Removed print statement that would print what the user typed 
# 11/11/'26 (Bug Fix)

- quit not exiting outshell
- Added missing data types in params
- Removed if-else block in help command i forgot to remove

# 10/11/'26 (Bug Fix)

- Fixed build error

# 7/11/'26 (Bug Fix)

- Added semicolon for getcwd
- Removed unused vars
- Fixed prompt for Unix-like operating systems

# 7/11/'26 (Bug Fix)

- Fixed text not aligned to center in README.md

# 3/11/'26 (Bug Fix)

- Fixed README download bug
- Fixed cd command
- Removed ambiguous L in a print statement

# 29th October 2026 (major update)

## 1.0.0

# Commands
- echo
- quit
- cd
- pwd
- help

# 27th October 2026 (bug fix)

## 0.0.1

- Removed a print statement I forgot to remove from main function. It would print out whatever the user input.
