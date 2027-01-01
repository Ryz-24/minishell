# minishell

**A Unix shell written from scratch in C.** It parses command lines into a tree and runs them with pipes, redirections, subshells, logical operators and wildcards, using Bash as the reference.

```
minishell$ echo "hello $USER" | tr a-z A-Z
HELLO RUBA
minishell$ false && echo a || echo b
b
minishell$ (cd / && pwd) && echo *.c
/
main.c shell_init.c
minishell$ ls /nope || echo "failed with $?"
ls: cannot access '/nope': No such file or directory
failed with 2
```

## Quick start

On Ubuntu or WSL:

```bash
sudo apt install build-essential libreadline-dev
git clone https://github.com/Ryz-24/minishell.git
cd minishell
make
./minishell
```

## Features

| Feature | Examples |
|---|---|
| Programs from `PATH`, or by path | `ls -la`, `/bin/echo hi` |
| Pipes | `cat file \| grep word \| wc -l` |
| Redirections and heredocs | `< in`, `> out`, `>> log`, `<< END` |
| Logical operators | `make && ./minishell`, `false \|\| echo failed` |
| Subshells | `(cd / && pwd)`, `(echo a && echo b) \| wc -l` |
| Wildcards in the current folder | `echo *.c` |
| Variables and exit status | `$HOME`, `$?` |
| Single and double quotes | `"$USER"` expands, `'$USER'` does not |
| Builtins | `echo -n`, `cd`, `pwd`, `export`, `unset`, `env`, `exit` |
| Signals | `Ctrl-C`, `Ctrl-D` and `Ctrl-\` |

It also has command history and reports syntax errors before running anything.

## How it works

```mermaid
flowchart LR
    A[Input line] --> B[Lexer]
    B -->|tokens| C[Syntax check]
    C --> D[Parser]
    D -->|tree| E[Executor]
    E <-->|each command| F[Expander]
```

The parser turns `false && echo a || echo b` into this tree:

```mermaid
flowchart TD
    OR["||"] --> AND["&&"]
    OR --> B["echo b"]
    AND --> F["false"]
    AND --> A["echo a"]
```

The executor runs the left side of each operator, then uses its exit status to decide whether to run the right side.

| Folder | Job |
|---|---|
| `lexer/` | Splits the line into words and operators |
| `parser/` | Checks the syntax and builds the tree |
| `expander/` | Replaces variables and wildcards, and removes quotes |
| `executor/` | Runs the tree: processes, pipes, files, heredocs and signals |
| `builtins/` | Commands the shell runs itself |
| `libft/` | My own C library |

## Design decisions

- **Expand late.** Each command is expanded just before it runs, so `export V=1 && echo $V` prints `1`.
- **Brackets reuse the parser.** A subshell is a command that holds another tree, so nested brackets work without special code.
- **Subshells run in a child process.** A `cd` inside brackets does not move the main shell.
- **Builtins run in the shell itself** when they are alone, because `cd` and `export` have to change it. In a pipeline, they run in a child process, like in Bash.
- **Heredocs are read first.** All their text is read before anything runs, even for commands that get skipped.

## Limits

- No `;`, background jobs (`&`) or backslash escapes
- Wildcards work only in the current folder, so `src/*.c` is not expanded
- Variables inside heredocs are not expanded
