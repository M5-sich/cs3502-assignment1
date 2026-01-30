#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
int main() {

	int pipefd[2];
	pid_t pid;
	char buffer[100];
	char *message = "Hello from parent!";

	// TODO: Create pipe using pipe(pipefd)
        int status = pipe(pipefd);

	// Check for errors (pipe returns -1 on failure)

	if (status == -1) {
		printf("Failed to create pipe\n");
		return 1;
	}

	// TODO: Fork the process

	pid = fork();

	if (pid == 0) {
		// Child process
		// TODO: Close the write end (child only reads)
		// TODO: Read from pipe into buffer
		// TODO: Print the received message
		// TODO: Close read end

		close(pipefd[1]);
		read(pipefd[0],buffer,sizeof(buffer));
		printf("Message from the parent: %s", buffer);
		close(pipefd[0]);
	} else {
		// Parent process
		// TODO: Close the read end (parent only writes)
		// TODO: Write message to pipe
		// TODO: Close write end
		// TODO: Wait for child to finish

		close(pipefd[0]);
		//I needed to use string length here since i cannot
		//get sizeof(message) since it is a pointer
		write(pipefd[1],message,strlen(message)+1);
		close(pipefd[1]);
		wait(NULL);

	}

	return 0;

}
