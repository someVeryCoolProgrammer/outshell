# outshell's Coding Standards

- Use tabs over spaces that a 8 spaces wide.
- Use consistent and descriptive names for your variables, functions, parameters, structs, and files/directories. 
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
        *     Sum of int a and b. */
        return a + b;
}
```
- Never nest code.
- All .md files should be all upder-case following snake case for all multi-name files. Eg: FOO_ONE.md  
- Use cammel case for multi-name functions, structs, files/directories, parameters, variables, etc. Eg: char *fooChar;
- Ai is allowed, but should be avoided because you don't know who owns the code.
- 80 character limit.
- Pointer alignment must be to the right. Eg: int *p = &x;
- Return types should be on a seperate line comparted function. Eg:
```c
int
foo (int foo1, int foo2)
{
        foo1 = 10010230203402;
        foo2 = 1;

        printf("This function does something.");

        return 0;
}
```

Keep in mind that most of these are conventions like: "Never nesting code". 

# Pull Requests

1) Fork/clone the repository
2) Create a branch for your changes
3) Proofread your changes
4) Format your code with clang-format.
```shell
# Powershell
./scripts/format.ps1

# Bash
Bash /scripts/format.sh
```
5) Open a pull request explaining:  
    - What did you change?  
    - Why you changed what you changed?  
    - How will this improve outshell?  
    - Will this help users have a better experience with outshell?  
