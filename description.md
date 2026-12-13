# Quash – Custom Unix Shell

A custom command-line shell developed in C that replicates core functionality of Unix/Linux shells such as Bash. The project implements command parsing, built-in commands, process creation and execution, background processing, signal handling, and I/O redirection.

## Project Overview

Quash is a command-line interpreter that allows users to interact with a Unix/Linux operating system by entering commands directly into a terminal.

The shell processes user input, separates commands from their arguments, identifies built-in operations, and executes external programs. It uses process management system calls to create child processes, execute programs, and manage foreground and background execution.

The project also implements signal handling to prevent the shell from terminating when a user interrupts a foreground process. Additional functionality includes environment variable management, automatic process termination for long-running foreground commands, and input/output redirection.

## Features

- **Command Parsing:** Reads and tokenizes user input to identify commands, arguments, and flags.
- **Built-in Commands:** Implements common shell commands, including `cd`, `pwd`, `echo`, `env`, `setenv`, and `exit`.
- **Environment Variable Expansion:** Supports accessing environment variables using `$` notation.
- **External Command Execution:** Executes system programs using process creation and execution system calls.
- **Foreground Processes:** Executes commands and waits for child processes to complete.
- **Background Processes:** Supports running commands in the background using the `&` operator.
- **Signal Handling:** Handles `SIGINT` (Ctrl+C) to prevent the shell itself from terminating when interrupting foreground processes.
- **Process Timeout:** Automatically terminates foreground processes that run longer than 10 seconds.
- **I/O Redirection and Piping:** Supports command input/output redirection and piping between processes.

## Built-in Commands

| Command | Description |
|---|---|
| `cd <directory>` | Changes the current working directory. |
| `pwd` | Displays the current working directory. |
| `echo <message>` | Prints messages and environment variable values. |
| `env` | Displays environment variables. |
| `env <variable>` | Displays the value of a specified environment variable. |
| `setenv <name>=<value>` | Creates or updates an environment variable. |
| `exit` | Terminates the shell. |

## How to Use

Quash operates entirely through the terminal. Users interact with the shell by entering commands at the displayed prompt.

### 1. Compile the Program

Clone the repository and navigate to the project directory.

Compile the shell using the provided Makefile:

```bash
make
```

### 2. Start Quash

Run the generated executable:

```bash
./shell
```

Once started, Quash displays the current working directory as its command prompt.

Example:

```text
/home/codio>
```

### 3. Execute Built-in Commands

Enter commands directly into the Quash prompt.

Display the current directory:

```bash
pwd
```

Change directories:

```bash
cd testDir1
```

Print a message:

```bash
echo hello world
```

Display environment variables:

```bash
env
```

Set an environment variable:

```bash
setenv greeting=hello
```

Access environment variables using `$` notation:

```bash
echo $greeting $HOME
```

Example output:

```text
hello /home/codio
```

### 4. Execute External Commands

Quash supports executing external programs available on the system's PATH.

Examples:

```bash
ls
```

```bash
ls -l
```

```bash
cp shell.c shell2.c
```

If a command cannot be found or executed, the shell reports the corresponding error.

### 5. Run Background Processes

Append `&` to a command to execute it in the background without waiting for it to finish.

Example:

```bash
a.out &
```

Quash immediately returns to the prompt while the background process continues executing.

### 6. Interrupt Foreground Processes

Press `Ctrl + C` while a foreground process is running to interrupt it.

The shell handles the `SIGINT` signal so that the shell itself remains active and returns to the command prompt.

### 7. Process Timeout

Foreground processes that exceed the 10-second execution limit are automatically terminated.

Processes that finish before the timeout are allowed to complete normally.

### 8. I/O Redirection and Piping

Quash supports redirecting command output to a file:

```bash
cat shell.c > outputfile
```

Redirecting file contents as command input:

```bash
more < shell.c
```

Piping the output of one command into another:

```bash
cat testData | grep "this"
```

These operations allow commands to exchange data and work together through standard input and output.

### 9. Exit Quash

To terminate the shell, enter:

```bash
exit
```

## Technologies & Concepts

**Languages and Development Tools**
- C
- Codio
- Linux / Unix command-line environment
- GCC
- Makefile

**System Calls and Library Functions**
- `fork()` – Creates child processes.
- `execvp()` – Executes external programs.
- `wait()` / `waitpid()` – Manages child process completion.
- `getcwd()` / `chdir()` – Retrieves and changes the working directory.
- `getenv()` / `setenv()` – Accesses and modifies environment variables.
- `signal()` – Registers signal handlers.
- `kill()` – Sends signals to processes.
- `exit()` – Terminates processes.

## Project Structure

| File | Responsibility |
|---|---|
| `shell.c` | Main shell implementation, including command parsing, built-in commands, process execution, and signal handling. |
| `Makefile` | Compilation and build instructions. |
| `testData` | Test input file used to verify shell commands and I/O operations. |
| `testDir1`, `testDir2` | Test directories used to verify directory navigation. |

*Note: The project structure may vary depending on the final repository contents.*

## Design Choices & Implementation

### Command Parsing

The shell reads user input and tokenizes it into an argument array. The first token identifies the command, while subsequent tokens represent arguments and flags.

Environment variable expansion is performed during tokenization. When an argument begins with `$`, the shell uses `getenv()` to retrieve the corresponding value and substitutes it before executing the command.

This approach allows environment variables to be used with multiple commands rather than limiting expansion to `echo`.

### Built-in Command Implementation

Built-in commands are handled directly within the shell process instead of creating child processes.

For example, `cd` uses `chdir()` to modify the shell's current working directory. Executing this command in a child process would not change the working directory of the parent shell.

Similarly, `pwd` uses `getcwd()` to retrieve the current directory, while `setenv()` modifies the shell's environment.

### Process Creation and Execution

External commands are executed using a parent-child process model.

When a user enters an external command, the shell calls `fork()` to create a child process. The child uses `execvp()` to replace its process image with the requested program.

For foreground commands, the parent shell uses `wait()` or `waitpid()` to wait for the child process to finish before displaying another prompt.

This separation allows Quash to execute external programs without terminating its own execution.

### Background Process Management

Background execution is implemented by detecting the `&` character at the end of a command.

Unlike foreground processes, the shell does not wait for background processes to finish before accepting additional commands. This allows users to continue interacting with the shell while other programs execute.

### Signal Handling and Process Timeouts

Quash implements signal handling to manage keyboard interruptions.

The shell handles `SIGINT` so that pressing `Ctrl + C` interrupts the foreground operation without terminating the shell itself.

A 10-second execution limit is also implemented for foreground processes. The shell monitors the execution time and uses `kill()` to terminate processes that exceed the permitted duration.

### I/O Redirection and Piping

The shell supports I/O redirection and piping to allow external commands to exchange data.

Output redirection (`>`) directs command output into a specified file, while input redirection (`<`) allows commands to read from files.

Piping (`|`) connects the standard output of one process to the standard input of another, allowing multiple commands to operate together.

## Challenges & Learning Outcomes

This project provided practical experience implementing the fundamental mechanisms behind a Unix/Linux command shell.

**Project:** Quash – Custom Unix Shell  
**Project Type:** Operating Systems / Systems Programming  
**Language:** C  
**Environment:** Codio  
**Platform:** Linux / Unix
