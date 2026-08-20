/* Definitions and declarations of Prototypes to be used elsewhere */

#ifndef SIMPLESHELL_H /* if SIMPLESHELL_H not defined define it */
#define SIMPLESHELL_H

#include <stdio.h>

/* Buffer and argument limits */
#define MAX_BUFFER 1024
#define MAX_ARGS 64
#define MAX_PATH 4096
#define SEPARATORS " \t\n"

extern char **environ;

typedef struct {
    char *input_file;
    char *output_file;
    int append;
} Redirection;

/* Shell Operation Prototypes */
void display_prompt(void);
int read_line(FILE *input, char *buffer, int show_prompt);
void parse_line(char *buffer, char *args[]);
int execute_command(char *args[], char *raw_line);
int is_batch_mode(int argc);
int execute_external_command(char *args[], Redirection *redir, int background);
int parse_background(char *args[]);

void set_shell_env(char *argv0);
void update_pwd_env(void);

/* Command Prototypes */
int cmd_cd(char *args[]);
int cmd_clr(void);
int cmd_dir(char *args[]);
int cmd_environ(void);
int cmd_echo(char *raw_line);
int cmd_help(void);
int cmd_pause(void);

/* Redirection Prototypes */
void init_redirection(Redirection *redir);
int parse_redirection(char *args[], Redirection *redir);
int apply_redirection(Redirection *redir);
int redirect_internal_stdout(Redirection *redir, int *saved_stdout);
void restore_internal_stdout(int saved_stdout);

#endif // !SIMPLESHELL_H
