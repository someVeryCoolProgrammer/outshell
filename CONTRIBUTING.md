# outshell's Coding Standards

- Use tabs over spaces that a 8 spaces wide.
- Use DRY where appropriate.
- Never abbreviate code.
- Try to avoid nesting code.
- All .md files should be all upder-case following snake case. Eg: FOO_ONE.md  
- Use cammel case for multi-name functions, structs, files/directories, parameters, variables, etc. Eg: char *fooChar;
- 80 character limit.
- Pointer alignment must be to the right. Eg: int *p = &x;
- Return types should be on a seperate line comparted function.
```c
void
foo (int foo, int bar)
{
        // Do something
}
```

These rules exist to make outshell's code more readable. Following these rules to the best of your ability will allow you to have a higher change to get your pr accepted. 

# Pull Requests

1) Fork and clone the repository.
2) Create a branch for your changes.
3) Proofread your changes.
4) Push to your fork.
5) Create a pull request. 
