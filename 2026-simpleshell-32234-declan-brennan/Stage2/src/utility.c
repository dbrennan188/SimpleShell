/* Contains implemntation of all of our methods */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include "simpleshell.h"
#include <sys/types.h>
#include <sys/wait.h>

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

/* initialise redirection struct */
void init_redirection(Redirection *redir)
{
  /* values set to default */
    redir->input_file = NULL;
    redir->output_file = NULL;
    redir->append = 0;
}

/* Parses redirection symbols from args[] */
/* scans through the tokenised command lines and looks for <, >, >>, */
int parse_redirection(char *args[], Redirection *redir)
{
    int i, j;

    for (i = 0, j = 0; args[i] != NULL; i++) {
        if (strcmp(args[i], "<") == 0) {
            if (args[i + 1] == NULL) {
                fprintf(stderr, "Missing input file\n");
                return 0;
            }
            redir->input_file = args[++i];
        }
        else if (strcmp(args[i], ">") == 0) {
            if (args[i + 1] == NULL) {
                fprintf(stderr, "Missing output file\n");
                return 0;
            }
            /* store the output filename and mark overwrite mode */
            redir->output_file = args[++i];
            redir->append = 0;
        }
        else if (strcmp(args[i], ">>") == 0) {
            if (args[i + 1] == NULL) {
                fprintf(stderr, "Missing output file\n");
                return 0;
            }
            /* store the output filename and mark append mode */
            redir->output_file = args[++i];
            redir->append = 1;
        }
        /* normal command/argument token is kept in args[] */
        else {
            args[j++] = args[i];
        }
    }
    /* terminate closed argument list */
    args[j] = NULL;
    return 1;
}

/* apply stdin/stdout redirection using freopen */
int apply_redirection(Redirection *redir)
{
    /* input redirection */
    if (redir->input_file != NULL) {
        /* reopen stdin so reads come from input file */
        if (freopen(redir->input_file, "r", stdin) == NULL) {
            perror("input redirection failed");
            return 0;
        }
    }

    /* output redirection */
    if (redir->output_file != NULL) {
        if (redir->append) {
            /* append mode */
            if (freopen(redir->output_file, "a", stdout) == NULL) {
                perror("output redirection failed");
                return 0;
            }
          /* overwrite mode, truncate file before writing */
        } else {
            if (freopen(redir->output_file, "w", stdout) == NULL) {
                perror("output redirection failed");
                return 0;
            }
        }
    }

    return 1;
}

/* redirect stdout temporarily for internal commands */
/* echo, environ, dir, and help do not use execvp, so they cannot rely on child process redirection */
int redirect_internal_stdout(Redirection *redir, int *saved_stdout)
{
    /* if no output redirection, nothing is changed */
    if (redir->output_file == NULL) {
        *saved_stdout = -1;
        return 1;
    }

    fflush(stdout); /* flush current stdout bedore redirect */

    /* save current stdout file descriptor */
    *saved_stdout = dup(STDOUT_FILENO);
    if (*saved_stdout == -1) {
        perror("dup failed");
        return 0;
    }
    
    /* redirect stdout in append mode */
    if (redir->append) {
        if (freopen(redir->output_file, "a", stdout) == NULL) {
            perror("freopen failed");
            close(*saved_stdout);
            *saved_stdout = -1;
            return 0;
        }
    } else { /* redirect stdout in overwrite mode */
        if (freopen(redir->output_file, "w", stdout) == NULL) {
            perror("freopen failed");
            close(*saved_stdout);
            *saved_stdout = -1;
            return 0;
        }
    }

    return 1;
}

/* restore stdout after an internal command has finished */
void restore_internal_stdout(int saved_stdout)
{
    if (saved_stdout == -1) {
        return;
    }
    
    
    fflush(stdout); /* flush redirected output */
    dup2(saved_stdout, STDOUT_FILENO); /* restire original stdout */
    close(saved_stdout); /* close saved descriptor when it is no longer needed */
}

int parse_background(char *args[])
{
    int i = 0;

    while (args[i] != NULL) {
        i++;
    }

    if (i > 0 && strcmp(args[i - 1], "&") == 0) {
        args[i - 1] = NULL;
        return 1;
    }

    return 0;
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

/* implemntation of extenal commands */
int execute_external_command(char *args[], Redirection *redir, int background) {
    pid_t pid;
    char *shell_path;
    
    /* creates child process */
    pid = fork();

    /* failed fork */
    if (pid < 0) {
        perror("fork failed");
        return 1;
    }

    /* child process */
    else if (pid == 0) {
        /* get shell path already stored in the env */
        shell_path = getenv("shell");
        
        /* set parent=/full/path/to/simpleshell for child env */
        if (shell_path != NULL) {
            if (setenv("parent", shell_path, 1) != 0) {
                perror("setenv parent failed");
                exit(1);
            }
        }
        /* apply any i/o redirection before execvp */
        if (!apply_redirection(redir)) {
          exit(1);
        }    
        /*replace the child with requested program */
        execvp(args[0], args);

        /* only runs if execvp fails */
        perror("execvp failed");
        exit(1);
    }
    else {
        /* foreground command, waits until child finished */
      if (!background) {
        waitpid(pid, NULL, 0);
      } else { /* background command, do not wait, return prompt immediately */
          printf("[background pid %d]\n", pid);
        }
        
    }

    return 1;
}



/* executes internal commands with support for redirection and background execution */ 
int execute_command(char *args[], char *raw_line) {

  Redirection redir;
  int saved_stdout = -1;
  init_redirection(&redir);
  if (!parse_redirection(args, &redir)) {
    return 1;
  }

  int background = parse_background(args);

  if (args[0] == NULL) {
    return 1;
  }

    if (strcmp(args[0], "quit") == 0) {
        return 0;
    } else if (strcmp(args[0], "clr") == 0) {
      cmd_clr();
    } else if (strcmp(args[0], "dir") == 0) {
        if (!redirect_internal_stdout(&redir, &saved_stdout)){
          return 1;
        }
        cmd_dir(args);
        restore_internal_stdout(saved_stdout);
    } else if (strcmp(args[0], "environ") == 0) {
        if (!redirect_internal_stdout(&redir, &saved_stdout)){
          return 1;
        }
        cmd_environ();
        restore_internal_stdout(saved_stdout);
    } else if (strcmp(args[0], "cd") == 0) {
        cmd_cd(args);
    } else if (strcmp(args[0], "echo") == 0) {
        if (!redirect_internal_stdout(&redir, &saved_stdout)) {
          return 1;
        }
        cmd_echo(raw_line);
        restore_internal_stdout(saved_stdout);
    } else if (strcmp(args[0], "help") == 0) {
        if (!redirect_internal_stdout(&redir, &saved_stdout)) {
          return 1;
        }
        cmd_help();
        restore_internal_stdout(saved_stdout);
    } else if (strcmp(args[0], "pause") == 0) {
        cmd_pause();
    } else { /* passes external commands */
        execute_external_command(args, &redir, background);
    }
    
    return 1;
}
