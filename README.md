# Minishell

A lightweight Unix shell written in C as part of the **42 School** curriculum. The project aims to recreate the fundamental behavior of Bash while exploring Unix processes, file descriptors, command parsing and memory management.

## Features

- Interactive command prompt using GNU Readline.
- Command tokenization and parsing.
- Single and double quote handling.
- Environment variable expansion.
- Execution of external commands and built-in commands.
- Pipes and input/output redirections.
- Here-document handling.
- Signal handling and resource cleanup.

## Technologies

- C
- GNU Readline
- Unix/POSIX system calls
- Makefile
- AddressSanitizer (ASan)

## Installation

### Prerequisites

You need a C compiler, Make and the GNU Readline development library.

On Ubuntu or Debian:

```bash
sudo apt install build-essential libreadline-dev
```

On a restricted environment such as a 42 School workstation, use the preinstalled dependencies or contact your administrator if they are missing.

### Compilation

From the root of the repository:

```bash
make
```

The Makefile generates an executable named `minishell` and links it against GNU Readline.

### Run

```bash
./minishell
```

To leave the shell, use `exit` or Ctrl+D at an empty prompt, assuming standard Minishell behavior.

## Built-in Commands

The standard 42 Minishell built-ins are listed below. The supplied source filenames explicitly identify `echo`, `cd`, `pwd`, `export` and `exit`; verify the remaining built-ins and supported options against the implementation.

| Command | Description |
| --- | --- |
| `echo` | Display text, with standard support for `-n`. |
| `cd` | Change the current working directory. |
| `pwd` | Display the current working directory. |
| `export` | Set or export environment variables. |
| `unset` | Remove environment variables. |
| `env` | Display environment variables. |
| `exit` | Exit the shell. |

## Usage Examples

The following examples illustrate the expected shell behavior. They are not execution-tested against this repository.

### Execute commands

```bash
ls -la
pwd
echo "Hello, world!"
```

### Pipes

```bash
ls -la | grep .c
cat file.txt | wc -l
```

### Redirections

| Operator | Description |
| --- | --- |
| `<` | Read input from a file. |
| `>` | Write output to a file, truncating it if it exists. |
| `>>` | Append output to a file. |
| `<<` | Read input until a specified delimiter (heredoc). |
| `\|` | Connect one command's output to another command's input. |

```bash
echo "Hello" > output.txt
echo "World" >> output.txt
cat < output.txt
cat << EOF
Hello from Minishell
