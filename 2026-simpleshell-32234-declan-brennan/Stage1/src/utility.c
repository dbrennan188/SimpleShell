/* Contains implemntation of all of our methods */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include "simpleshell.h"

/* displays the shell prompt to the user, take from cwd */
void display_prompt(void)
{
    char cwd[PATH_MAX];

    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("%s> ", cwd);
    } else {
        printf("simpleshell> ");
    }
    fflush(stdout);
}

/* Read one line of input, from keyboard or batch file */
int read_line(FILE *input, char *buffer, int show_prompt)
{
    if (show_prompt) {
        display_prompt();
    }

    if (fgets(buffer, MAX_BUFFER, input) == NULL) {
        return 0;
    }

    return 1;
}

/* tokenises input line into words */
void parse_line(char *buffer, char *args[])
{
    int i = 0;
    /* get first token using separators */
    char *token = strtok(buffer, SEPARATORS);

    /* collect tokens untill there are no more tokens or our array is full */
    while (token != NULL && i < MAX_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, SEPARATORS);
    }

    args[i] = NULL;
}

/* set the sehll enviroment variable */
void set_shell_env(char *argv0)
{
    char fullpath[PATH_MAX];
    
    /* converts path into something simpler */
    if (realpath(argv0, fullpath) != NULL) {
        if (setenv("shell", fullpath, 1) != 0) {
            perror("setenv shell failed");
        }
    } else {
        /* If realpath fails, the shell can still run, but the problem is reported */
        perror("realpath failed");
    }
}

/* keep the PWD env var in sync with Current working directory */
void update_pwd_env(void)
{
    char cwd[PATH_MAX];

    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        if (setenv("PWD", cwd, 1) != 0) {
            perror("setenv PWD failed");
        }
    } else {
        perror("getcwd failed while updating PWD");
    }
}

/* Implements the command cd */
int cmd_cd(char *args[])
{
    char cwd[PATH_MAX];

    /*If the user just types: cd :: then report the current directory.*/
    if (args[1] == NULL) {
        if (getcwd(cwd, sizeof(cwd)) != NULL) {
            printf("%s\n", cwd);
            return 0;
        } else {
            perror("getcwd failed");
            return 1;
        }
    }
    
    /* Try to change into the directory given in args[1]. */
    if (chdir(args[1]) != 0) {
        perror("cd failed");
        return 1;
    }
    
    /* If chdir succeeded, update the PWD environment variable */
    update_pwd_env();
    
    return 0;
}

/* Implements command clr */
int cmd_clr(void)
{
    int rc = system("clear");
     
    if (rc == -1) {
        perror("clear failed");
        return 1;
    }
    
    return 0;
}

/* Implements the command dir */
int cmd_dir(char *args[])
{
    char command[MAX_BUFFER];

    if (args[1] == NULL) {
        /* No directory argument supplied: list current directory */
        snprintf(command, sizeof(command), "ls -al");
    } else {
        /* directory supplied: list contents of specified directory */
        snprintf(command, sizeof(command), "ls -al \"%s\"", args[1]);
    }

    if (system(command) == -1) {
        perror("dir failed");
        return 1;
    }

    return 0;
}

/* Implements command environ */
int cmd_environ(void)
{
    int i = 0;

    while (environ[i] != NULL) {
        printf("%s\n", environ[i]);
        i++;
    }

    return 0;
}

/* Implements command echo */
int cmd_echo(char *raw_line)
{
    char *start = raw_line;

    /* Skip any leading spaces or tabs before the command */
    while (*start == ' ' || *start == '\t') {
        start++;
    }

    /* Skip over the word "echo" if present */
    if (strncmp(start, "echo", 4) == 0) {
        start += 4;
    }

    /* Skip spaces/tabs after the word echo */
    while (*start == ' ' || *start == '\t') {
        start++;
    }

    /* Remove trailing newline if present, so output formatting is controlled by us. */
    char *newline = strchr(start, '\n');
    if (newline != NULL) {
        *newline = '\0';
    }

    /* Print the remainder of the line */
    printf("%s\n", start);

    return 0;
}

/* Implements command help */
int cmd_help(void)
{
    int rc;

    /* First try the expected manual location */
    rc = system("more manual/readme.txt");

    if (rc != 0) {
        fprintf(stderr, "Unable to open help file.\n");
        return 1;
    }

    return 0;
}

/* Implements command pause */
int cmd_pause(void)
{
    int ch;

    printf("Press Enter to continue...");
    fflush(stdout);

    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Discard all characters until Enter is reached */
    }

    return 0;
}

/* Decides which command the user entered and calls the correct function */
int execute_command(char *args[], char *raw_line)
{
    if (strcmp(args[0], "quit") == 0) {
        return 0;
    } else if (strcmp(args[0], "clr") == 0) {
        cmd_clr();
    } else if (strcmp(args[0], "dir") == 0) {
        cmd_dir(args);
    } else if (strcmp(args[0], "environ") == 0) {
        cmd_environ();
    } else if (strcmp(args[0], "cd") == 0) {
        cmd_cd(args);
    } else if (strcmp(args[0], "echo") == 0) {
        cmd_echo(raw_line);
    } else if (strcmp(args[0], "help") == 0) {
        cmd_help();
    } else if (strcmp(args[0], "pause") == 0) {
        cmd_pause();
    } else {
        if (system(raw_line) == -1){
          perror("system failed");
        }
    }
    
    return 1;
}
