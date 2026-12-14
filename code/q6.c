#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


#define BUFFER_SIZE 1024
#define MAX_ARGS (BUFFER_SIZE / 2 + 1)

const char *welcome_message_line =
    "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n";
const char *prompt = "enseash$ ";
const char *exit_message_line = "Merci d'avoir utilisé le Shell ENSEA. À bientôt !\n";

int main(int argc, char **argv){
    
    char buffer[BUFFER_SIZE];
    int status;
    struct timespec start, now;


    write(STDOUT_FILENO, welcome_message_line, strlen(welcome_message_line));

    while (1) {
        char *args[MAX_ARGS];
        char *token;
        char *saveptr;
        size_t argc = 0;
        ssize_t bytes_read;
        pid_t pid;
        int status;
        struct timespec start, end;

        write(STDOUT_FILENO, prompt, strlen(prompt));
        read(STDIN_FILENO, buffer, sizeof(buffer));


        // test Exit + Ctrl + D (EOF)
        if(strncmp(buffer, "exit", 4) == 0 || strncmp(buffer, "\x04", 1) == 0){
            write(STDOUT_FILENO, exit_message_line, strlen(exit_message_line));
            break;
        }

        if (argc == 0) {
            args[0] = "date";
            args[1] = NULL;
        }

        if (clock_gettime(CLOCK_MONOTONIC, &start) == -1) {
            perror("clock_gettime");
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
                waitpid(pid, &status, 0);
            }
        }
        // test other commands
        else{
            write(STDOUT_FILENO, buffer, strlen(buffer));
        }


        // on prend le temps à ce point ci 
        clock_gettime(CLOCK_MONOTONIC, &start);          //temps écoulé depuis un point fixe arbitraire, non affecté par les changements d'heure système 


        if (WIFEXITED(status)) {
            clock_gettime(CLOCK_MONOTONIC, &now);               // On a la différence de temps ici
            printf("[exit: %d | %ld ns]\n", WEXITSTATUS(status), now.tv_sec);
        } 
        else if (WIFSIGNALED(status)) {
            clock_gettime(CLOCK_MONOTONIC, &now);
            printf("[exit: %d | %ld ns]\n", WTERMSIG(status), now.tv_sec);
        }
        fflush(stdout);
    }

    return EXIT_SUCCESS;



}
