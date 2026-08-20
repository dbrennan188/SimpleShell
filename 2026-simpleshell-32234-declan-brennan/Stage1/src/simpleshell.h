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

/* Shell Operation Prototypes */
void display_prompt(void);
int read_line(FILE *input, char *buffer, int show_prompt);
void parse_line(char *buffer, char *args[]);
int execute_command(char *args[], char *raw_line);
int is_batch_mode(int argc);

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

#endif // !SIMPLESHELL_H
