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

    while(1){
        write(STDOUT_FILENO, prompt, strlen(prompt));
        read(STDIN_FILENO, buffer, sizeof(buffer));


        // test Exit + Ctrl + D (EOF)
        if(strncmp(buffer, "exit", 4) == 0 || strncmp(buffer, "\x04", 1) == 0){
            break;
        }  
        // test empty line 
        else if (strncmp(buffer, "\n", 1) == 0){
            pid_t pid = fork();
            if(pid == -1){
                perror("fork");
                exit(EXIT_FAILURE);
            }
            else if(pid == 0){
                execlp("date", "date", NULL);
                perror("execlp");
                exit(EXIT_FAILURE);
            }
            else{
                wait(NULL);
            }
            continue;
        }
        // test fortune command
        else if(strncmp(buffer, "fortune", 7) == 0){
            pid_t pid = fork();
            if(pid == -1){
                perror("fork");
                exit(EXIT_FAILURE);
            }
            else if(pid == 0){
                execlp("fortune", "fortune", NULL);
                perror("execlp");
                exit(EXIT_FAILURE);
            }
            else{
                wait(NULL);
            }
        }
        // test other commands
        else{
            write(STDOUT_FILENO, buffer, strlen(buffer));
        }
    }

    return EXIT_SUCCESS;
}