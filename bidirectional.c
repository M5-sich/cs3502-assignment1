#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main() {
  	int pipefds1[2];
	int pipefds2[2];
	int pipe1status;
	int pipe2status;
   	int pid;
   	char pipe1message[20] = "Hi child";
   	char pipe2message[20] = "Hello parent";
   	char readmessage[20];

	//creating and checking status for pipe 1
	pipe1status = pipe(pipefds1);
	if (pipe1status == -1) {
		printf("Unable to create pipe 1 \n");
		return 1;
   	}

	//creating and checking status for pipe 2
	pipe2status = pipe(pipefds2);
        if (pipe2status == -1) {
                printf("Unable to create pipe 2 \n");
                return 1;
        }

	//creating and checking fork status
   	pid = fork();
	if (pid == -1) {
    		perror("fork failed");
    		return 1;
	}


	if (pid > 0) { 
		// Parent Process. Goal for this process is actions being done to/from parent 
		//and then read from the child using pipe 2. That means all other pipe ends should be closed. 
      		close(pipefds1[0]); // Close pipe 1 read since child is not reading yet.
      		close(pipefds2[1]); // Close pipe2 write since child is not writing yet.

      		printf("Parent: Writing to pipe 1 Message is %s\n", pipe1message);
      		write(pipefds1[1], pipe1message, strlen(pipe1message) + 1);

      		read(pipefds2[0], readmessage, sizeof(readmessage));
      		printf("Parent: Reading from pipe 2 Message is %s\n", readmessage);

		//closing the rest of the ends assosiated with whats going to/from parent
      		close(pipefds1[1]);
      		close(pipefds2[0]);
      		wait(NULL); //waiting for child proces to finish

 	}
	else { // Child process. Goal is completing any child action/reaction
      		close(pipefds1[1]); // Close pipe1 write end since the parent is not writign anything right now.
      		close(pipefds2[0]); // Close pipe2 read end since the parent is not reading anything yet.

      		read(pipefds1[0], readmessage, sizeof(readmessage));
      		printf("Child: Reading from pipe 1 Message is %s\n", readmessage);

      		printf("Child: Writing to pipe 2 Message is %s\n", pipe2message);
      		write(pipefds2[1], pipe2message, strlen(pipe2message) + 1);

		// closing all the rest of the pipes as child is done. 
      		close(pipefds1[0]);
      		close(pipefds2[1]);
   	}

   	return 0;
}
