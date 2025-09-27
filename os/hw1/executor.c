#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

int main() {
	// Command definitions
	char *command1[] = {"ls", "-l", NULL};
	char *command2[] = {"wc", "-l", NULL};
	
	// File descriptors
	int fd_out1 = STDOUT_FILENO;		// Default stdout
	int fd_in1 = STDIN_FILENO;			// Default stdin
	int fd_out2 = open("a.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	int fd_in2 = STDIN_FILENO;			// Will be replaced by pipe

	// Wait for children with status reporting
	int status1 = 0;
	int status2 = 0;
	
	// Create pipe
	int pipefd[2];
	if (pipe(pipefd) == -1)
	{
		perror("pipe");
		exit(EXIT_FAILURE);
	}

	// First process (ls -l)
	pid_t	pid1 = fork();
	if (pid1 == -1)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}
	else if (pid1 == 0)
	{
		// Child 1: Setup redirection
		close(pipefd[0]);					// Close unused read end
		dup2(pipefd[1], STDOUT_FILENO);		// Redirect stdout to pipe
		close(pipefd[1]);					// Close original pipe write end
		// Execute first command
		execvp(command1[0], command1);
		perror("execvp");
		exit(EXIT_FAILURE);
	}

	// Second process (wc -l)
	pid_t	pid2 = fork();
	if (pid2 == -1)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}
	else if (pid2 == 0)
	{
		// Child 2: Setup redirection
		close(pipefd[1]);				// Close unused write end
		dup2(pipefd[0], STDIN_FILENO);	// Redirect stdin from pipe
		close(pipefd[0]);				// Close original pipe read end
		dup2(fd_out2, STDOUT_FILENO);	// Redirect stdout to file
		close(fd_out2);					// Close original file descriptor
		// Execute second command
		execvp(command2[0], command2);
		perror("execvp");
		exit(EXIT_FAILURE);
	}

	// Parent process
	close(pipefd[0]);
	close(pipefd[1]);
	close(fd_out2);

	waitpid(pid1, &status1, 0);
	printf("'ls -l' (PID %d) exited with status %d\n", pid1, WEXITSTATUS(status1));
	waitpid(pid2, &status2, 0);
	printf("'wc -l' (PID %d) exited with status %d\n", pid2, WEXITSTATUS(status2));

	printf("Pipeline executed successfully. Output written to a.txt\n");
	return (0);
}







