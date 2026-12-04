# outshell's Coding Standards

- Use tabs over spaces that a 8 spaces wide.
- Use DRY where appropriate.
- Document all functions somewhat like google style docstrings in python. You never want to state what the function does as that should be done by the name of your function. 
```C
// How to document functions.
// You should only describe what the function does only if your function has multiple jobs which cannot be represented as a word or short phrase. 

int
add(int a, int b)
{
        /*
        * Args:
        *     a: The first int the user provides.
        *     b: The second int the user provides.
        * Returns:
        *     Sum of a and b. */
        return a + b;
}
```
- Never nest code.
- All .md files should be all upder-case following snake case. Eg: FOO_ONE.md  
- Use cammel case for multi-name functions, structs, files/directories, parameters, variables, etc. Eg: char *fooChar;
- 80 character limit.
- Pointer alignment must be to the right. Eg: int *p = &x;
- Return types should be on a seperate line comparted function.
```c
void
foo (int foo, int bar)
{
        int foo = 10010230203402;
        int bar = 1;
}
```

Keep in mind that most of these are conventions like and some may be enforced by the formatter. Following these will make it easier for other people to read your code, and you will have a higher chance of getting your code accepted. 

# Pull Requests

1) Fork and clone the repository.
2) Create a branch for your changes.
3) Proofread your changes.
4) Format your code with clang-format.
```shell
# Powershell
./scripts/format.ps1

# Bash
bash ./scripts/format.sh
```
5) Create a pr. 
