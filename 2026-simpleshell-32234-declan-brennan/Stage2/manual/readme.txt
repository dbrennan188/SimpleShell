simpleshell - Stage 2 User Manual

OVERVIEW
simpleshell is a basic UNIX-style command shell written in C.
It supports built-in commands, batch mode, external commands, background
execution, and basic input/output redirection.

BUILDING THE PROGRAM
To build the shell, type:

make

This creates the executable:
bin/simpleshell

RUNNING THE SHELL
To start the shell in interactive mode, type:

./bin/simpleshell

The shell displays the current working directory as the prompt.

BATCH MODE
The shell can read commands from a file. To do this, type:

./bin/simpleshell batchfile

where batchfile is a text file containing one command per line.
When the end of the file is reached, the shell exits.

INTERNAL COMMANDS

cd [directory]
Changes the current directory.
If no directory is given, the shell displays the current directory.

clr
Clears the terminal screen.

dir [directory]
Lists the contents of the given directory using a detailed listing.
If no directory is given, the current directory is listed.

environ
Displays all environment variables.

echo <text>
Displays the text entered after echo.

help
Displays this manual.

pause
Pauses the shell until the user presses Enter.

quit
Exits the shell.

EXTERNAL COMMANDS
Any command that is not one of the internal commands is treated as an external
command. External commands are executed by forking a child process and then
running the command with execvp().

Examples:
date
pwd
ls -al
cat file.txt

BACKGROUND EXECUTION
An external command can be run in the background by placing & at the end of
the command line.

Example:
sleep 10 &

In this case the shell returns immediately to the prompt while the program
continues running in the background.

Background execution is only implemented for external commands.

I/O REDIRECTION
simpleshell supports input and output redirection.

Input redirection:
program < inputfile

This replaces standard input with the contents of inputfile.

Output redirection:
program > outputfile

This sends standard output to outputfile.
If the file already exists, it is overwritten.

Append output redirection:
program >> outputfile

This sends standard output to outputfile.
If the file already exists, output is appended to the end.

Examples:
sort < names.txt
date > today.txt
echo hello world > message.txt
environ > env.txt
sort < names.txt > sorted.txt
echo another line >> message.txt

For internal commands, output redirection is implemented for:
dir
environ
echo
help

ENVIRONMENT
The shell sets the environment variable:

shell=/full/path/to/simpleshell

When an external command is executed, the child process is given:

parent=/full/path/to/simpleshell

The shell also updates the PWD environment variable when the current directory
changes.

NOTES
- Command names are case-sensitive.
- The prompt shows the current working directory.
- In batch mode, commands are read from a file instead of the keyboard.
- Redirection symbols (<, >, >>) and the background symbol (&) should be
  separated from other tokens by spaces.
- Background execution is intended for external commands only.
- Invalid commands or missing files should produce an error message.