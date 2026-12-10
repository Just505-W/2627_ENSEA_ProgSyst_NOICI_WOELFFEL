#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h> 

#define BUFFER_SIZE 1024
const char *welcome_message_line = "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n";
const char *prompt = "enseash$ ";

int main(int argc, char **argv){
    
    char buffer[BUFFER_SIZE];

    write(STDOUT_FILENO, welcome_message_line, strlen(welcome_message_line));
    write(STDOUT_FILENO, prompt, strlen(prompt));

    read(STDIN_FILENO, buffer, sizeof(buffer));

    return EXIT_SUCCESS;
}