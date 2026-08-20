/* Main executable soucre file for simple shell.  */
/* Contains main function to start shell, handles file inputs, check user input to be passed to a function. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "simpleshell.h"

int main(int argc, char *argv[]){

  FILE *input = stdin;
  char buffer[MAX_BUFFER];
  char original[MAX_BUFFER];
  char *args[MAX_ARGS];
  int show_prompt = 1;

  set_shell_env(argv[0]);
  update_pwd_env();
  
  /* check for correct number of files */
  if (argc > 2){
    fprintf(stderr, "Incorrect Use: Please Only Input One File\n");
    return 1;
  }
  
  /* Opens file from arguments. Error out if NULL */
  if (argc == 2){
    input = fopen(argv[1], "r");
    if (input == NULL){
      perror("Error opening file");
      return 1;
    }
    show_prompt = 0;
  }

  /* Command loop to check for inputs */
  while (read_line(input, buffer, show_prompt)){
    strcpy(original, buffer);
    parse_line(buffer, args);

    if (args[0] == NULL) {
      continue;
    }

    if (!execute_command(args, original)){
      break;
    }
  }

  if (input!= stdin){
    fclose(input);
  }
  return 0;
}
