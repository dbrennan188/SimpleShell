simpleshell - Stage 1 User Manual

OVERVIEW
simpleshell is a basic UNIX-style command shell written in C.
It allows the user to enter commands, run a small set of built-in commands,
and work either interactively or from a batch file.

BUILDING THE PROGRAM
To build the shell, type:

make

This creates the executable file:
simpleshell

RUNNING THE SHELL
To start the shell in interactive mode, type:

./simpleshell

The shell will display the current working directory as the prompt.

BATCH MODE
The shell can also read commands from a file. To do this, type:

./simpleshell batchfile

where batchfile is the name of a text file containing one command per line.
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

NOTES
- Command names are case-sensitive.
- The prompt shows the current working directory.
- If an invalid directory or command is entered, an error message is displayed.
