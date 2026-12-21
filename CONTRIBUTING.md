# outshell's Coding Standards

- Use tabs over spaces that a 8 spaces wide.
- Use DRY where appropriate.
- Never abbreviate code.
- Try to avoid nesting code.
- All .md filenames should use uppercase snake_case. Eg: FOO_ONE.md
- Use snake_case for multi word names. This includes functions, structs,
  files/directories, parameters, and variables. Eg: int foo_bar.
- Constants and .md files should use UPPER_SNAKE_CASE. Eg: const int foo = 0; 
- 80 character limit.
- Pointer alignment must be to the right. Eg: int *p = &x;
- Return types should be on a seperate line comparted function.
```c
// Ignore the usage of spaces here. 
void
foo (int foo, int bar)
{
        printf("I am function foo...); 
}
```

These rules exist to make outshell's code more readable. Following these rules to the 
best of your ability will allow you to have a higher chance to get your PR accepted. 

# Pull Requests

1) Fork and clone the repository.
2) Create a branch for your changes.
3) Proofread your changes.
4) Push to your fork.
5) Create a pull request. 
