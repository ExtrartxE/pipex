# pipex

## English
A program that reproduces the shell pipe: `./pipex file1 "cmd1" "cmd2" file2` behaves like `< file1 cmd1 | cmd2 > file2`.

**Skills:** C, UNIX processes (`fork`, `execve`, `waitpid`), pipes, file descriptor redirection (`dup2`), `PATH` resolution.

## Français
Un programme qui reproduit le pipe du shell : `./pipex file1 "cmd1" "cmd2" file2` se comporte comme `< file1 cmd1 | cmd2 > file2`.

**Compétences :** C, processus UNIX (`fork`, `execve`, `waitpid`), pipes, redirections (`dup2`), recherche dans le `PATH`.

```bash
make
./pipex infile "ls -l" "wc -l" outfile
```
