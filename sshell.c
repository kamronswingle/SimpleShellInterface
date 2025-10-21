/*
    Name: Kamron Swingle
    Course: CPSC 380 - Operating Systems
    Email: swingle@chapman.edu
    School: Chapman University
*/

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_LINE 80
#define MAX_STRING_BYTES 1024

int main(void)
{
    int should_run = 1; // Main loop flag, this is just a flag to either have the loop continue or quit


    char command[MAX_STRING_BYTES]; // The whole string the user typed
    char* args[MAX_LINE/2 + 1]; // string containing broken up command string by token

    while (should_run) { // Loops through ensuring terminal stays open unless -1 is detected
        fputs("osh> ", stdout);
        fflush(stdout);

        char* userString = fgets(command, MAX_STRING_BYTES, stdin); // Gets user input and assigns it to command string

        if (userString == NULL) { // Handles the case where user tries breaking out of this shell with a command (Mac: command + D)
            printf("\n");
            break;
        }

        size_t commandLength = strlen(command); // This removes the newline after hitting enter when entering a command, this is needed
        if (commandLength > 0 && command[commandLength - 1] == '\n') {
            command[commandLength - 1] = '\0';
        }

        if (strcmp(command, "exit") == 0) { // If the user types "exit" as their command, the program exits
            should_run = 0;
            continue;
        }

        int background = 0; // This checks if a user wants to run a command in the background
        if (commandLength > 0 && command[commandLength - 2] == '&') {
            background = 1;
            command[commandLength - 2] = '\0'; // removing the & the user entered but adding it to the command string
        }

        int commandCount = 0;
        char* token = strtok(command, " ");
        while (token != NULL && commandCount < MAX_LINE - 1) {
            args[commandCount] = token;
            commandCount++;
            token = strtok(NULL, " ");
        }
        args[commandCount] = NULL; // execvp needs array to end in NULL to know when to terminate

        if (commandCount == 0) { // If there is an empty line just continue and redisplay prompt
            continue;
        }


        pid_t pid = fork(); // Forking a child process
        if (pid == 0) { // pid = 0 if child process is sucessfully created and this is the child's pid
            execvp(args[0], args); // Command to run a child process
            perror("execvp"); // If execvp works, this will never run, if it fails, it will continue here and we print an error
            return 1; // "zombie child" situation is avoided with this, returning 1 signals an error to the parent
        }
        else if (pid > 0) { // fork is succeeded and this is the pid of the child
            if (!background) {
                waitpid(pid, NULL, 0); // For example, saying sleep 5 without & means the program will wait until the child process (sleep)
            }                          //   is done
        }
        else { // 
            perror("fork");
        }
    }

    return 0;
}