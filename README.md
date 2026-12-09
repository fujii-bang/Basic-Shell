# BasicShell

A minimalist shell implementation in C featuring core Unix shell functionality. This project demonstrates process management, I/O redirection, piping, and signal handling.

## Features

### Built-in Commands
- **`exit`** - Exit the shell
- **`cd [path]`** - Change current working directory
- **`prev`** - Execute the previous command
- **`help`** - Display command and operator documentation
- **`source [file]`** - Execute commands from a file

### Operators

#### Command Sequencing
- **`;`** - Execute commands sequentially
- **`&&`** - Execute right command only if left succeeds (exit code 0)
- **`||`** - Execute right command only if left fails (non-zero exit code)

#### I/O Redirection
- **`<`** - Redirect stdin from file
- **`>`** - Redirect stdout to file (overwrite)
- **`>>`** - Redirect stdout to file (append)

#### Piping
- **`|`** - Pipe stdout of left command to stdin of right command

#### Background Execution
- **`&`** - Run command in background (non-blocking)

### Variables
- **`$VAR`** - Expand environment variables (e.g., `$HOME`, `$PATH`, `$USER`)

## Building

```bash
make              # Compile the shell
make clean        # Remove compiled files
make valgrind     # Run under Valgrind leak checker (Linux) or leaks (macOS)
make test         # Run test suite
```

## Usage

```bash
./shell
```

The shell will display a prompt (`shell $`) and wait for input. Enter any command or use the operators listed above.

### Examples

```bash
# Simple commands
shell $ echo "Hello, World!"
Hello, World!

# Conditional execution
shell $ echo "First" && echo "Second"
First
Second

shell $ false || echo "Fallback command"
Fallback command

# Redirection
shell $ echo "test" > file.txt
shell $ cat file.txt
test
shell $ echo "append" >> file.txt

# Piping
shell $ echo "hello world" | grep world
hello world

# Background execution
shell $ sleep 100 &
[1234]

# Environment variables
shell $ echo $HOME
/Users/username

# Combining operators
shell $ grep "pattern" input.txt | sort > output.txt
shell $ cat output.txt && echo "Done"
```

## Implementation Details

### Architecture
- **`shell.c`** - Main shell loop and command processing
- **`tokenize.c`** - Tokenization of input into shell tokens
- **`vect.c`** - Dynamic vector data structure for storing tokens

### Key Functions
- `main()` - Shell REPL loop
- `execute()` - Fork and execute external commands
- `sequence()` - Handle `;` operator
- `conditionalOP()` - Handle `&&` and `||` operators
- `pipeOP()` - Handle `|` operator
- `redirectOP()` - Handle `<`, `>`, `>>` operators
- `backgroundOP()` - Handle `&` operator
- `expandVariables()` - Expand `$VAR` environment variables

### Process Management
- Uses `fork()` to create child processes
- Uses `execvp()` to execute external commands
- Uses `waitpid()` for synchronous command execution
- Uses `pipe()` for inter-process communication

## Testing

Run the test suite with:

```bash
make test
```

This executes Python test scripts in the `tests/` directory that verify shell functionality.

## Notes

- The shell handles quoted strings (single and double quotes) via the tokenizer
- Built-in commands (cd, exit, help, source, prev) don't spawn new processes
- External commands are executed in child processes
- Background processes are not tracked or managed with `jobs`/`fg`/`bg` commands
- No support for command history file persistence
- Quote escaping and some advanced shell features are not implemented

## Requirements

- GCC or compatible C compiler
- POSIX-compliant system (Linux, macOS, Unix)
- Python 3 (for running tests)
