//150210074//
//UGUR ERKAN BOL//






#include <stdio.h>  // Include standard input/output library for functions like printf, perror, etc.
#include <stdlib.h>  // Include standard library for functions like exit, malloc, free, etc.
#include <unistd.h>  // Include UNIX standard library for functions like fork, pipe, close, etc.
#include <fcntl.h>   // Include file control library for functions like open, file flags, etc.
#include <string.h>  // Include string handling library for functions like strcmp, strdup, etc.
#include <sys/wait.h>  // Include wait library for functions like waitpid to wait for child processes
#include <shell.h>  // Include our shell header file that contains command struct definition and other things

// Executor: This function executes the command list received from lexer and parser
void executor(List *command_list)  // Take the linked list of commands as input
{
    int in_fd = 0; // Initialize input file descriptor to 0 (stdin) for the first command in pipeline
    int pipefd[2];  // Array to hold the two ends of pipe: pipefd[0] for reading, pipefd[1] for writing
    pid_t pid;  // Variable to store process ID returned by fork()
    
    for (Node *node = command_list->head; node != NULL; node = node->next)  // Loop through each command in the list
    {
        command *cmd = (command *)node->content;  // Extract the command structure from current node
        
        // If there's another command after this one, create a pipe for them to communicate
        if (node->next != NULL)  // Check if this is not the last command
        {
            if (pipe(pipefd) < 0)  // Create a pipe and check if it failed
            {
                perror("pipe");  // Print error message with "pipe: " prefix
                exit(EXIT_FAILURE);  // Exit the program with failure status
            }
        }
        
        pid = fork();  // Create a new process
        if (pid < 0)  // Check if fork failed
        {
            perror("fork");  // Print error message with "fork: " prefix
            exit(EXIT_FAILURE);  // Exit the program with failure status
        }
        else if (pid == 0)  // This code runs in the child process
        {
            // ---- CHILD PROCESS ----
            // Handle input redirection
            if (cmd->fd_in != -1)  // If the command has a specific input file
            {
                dup2(cmd->fd_in, STDIN_FILENO);  // Redirect stdin to come from the specified file
                close(cmd->fd_in);  // Close the original file descriptor as it's no longer needed
            }
            else if (in_fd != 0)  // If we have input from a previous pipe
            {
                dup2(in_fd, STDIN_FILENO);  // Redirect stdin to come from the previous pipe
                close(in_fd);  // Close the original pipe descriptor as it's no longer needed
            }
            
            // Handle output redirection
            if (cmd->fd_out != -1)  // If the command has a specific output file
            {
                dup2(cmd->fd_out, STDOUT_FILENO);  // Redirect stdout to go to the specified file
                close(cmd->fd_out);  // Close the original file descriptor as it's no longer needed
            }
            else if (node->next != NULL)  // If there's another command after this one
            {
                dup2(pipefd[1], STDOUT_FILENO);  // Redirect stdout to go to the pipe
                close(pipefd[1]);  // Close the original write end of pipe as it's no longer needed
            }
            
            // Close any unnecessary file descriptors in the child process
            if (node->next != NULL)
                close(pipefd[0]);  // Close the read end of pipe in child since child only writes to it
                
            if (in_fd != 0)
                close(in_fd);  // Close the original input descriptor if it was from a pipe
                
            // Execute the command with its arguments
            execvp(cmd->args[0], cmd->args);  // Replace child process with the command
            perror("execvp");  // If execvp returns, it means it failed, so print error
            exit(EXIT_FAILURE);  // Exit child process with failure status
        }
        else  // This code runs in the parent process
        {
            // ---- PARENT PROCESS ----
            int status;  // Variable to store exit status of child
            waitpid(pid, &status, 0);  // Wait for the child process to finish
            cmd->exit_status = WIFEXITED(status) ? WEXITSTATUS(status) : -1;  // Store exit status in command struct
            
            // Close file descriptors that are no longer needed in parent
            if (in_fd != 0)
                close(in_fd);  // Close previous pipe input if we had one
                
            if (node->next != NULL)  // If this wasn't the last command
            {
                close(pipefd[1]);  // Close write end of pipe in parent since parent doesn't write to it
                in_fd = pipefd[0];  // Save read end of pipe for next command's input
            }
            else  // If this was the last command
            {
                in_fd = 0;  // Reset input to stdin for next pipeline if any
            }
        }
    }
}