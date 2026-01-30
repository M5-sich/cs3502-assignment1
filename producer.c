#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <getopt.h>


//including signal.h and pasting the pattern given in the assignment instruction.
//From my understanding this is a global flag which tells the main loop to stop running.
#include <signal.h>
volatile sig_atomic_t shutdown_flag = 0;

void handle_sigint(int sig) {
	(void)sig;
	shutdown_flag = 1;
}



//main paramaters needed for getopt
int main(int argc, char *argv[]) {
	FILE *input_stream = stdin;
	char *input_filename = NULL;
	int buffer_size = 4096;



	//Pattern used from assignment descrption that tells the OS call handle_sigint() when sigint happens
	struct sigaction sigint_action;
	sigint_action.sa_handler = handle_sigint;
	sigemptyset(&sigint_action.sa_mask);
	sigint_action.sa_flags = 0;
	sigaction(SIGINT, &sigint_action, NULL);


	// Parsing using getopt (taken from assignment example)
	int opt;
	while ((opt = getopt(argc, argv, "f:b:")) != -1) {
		switch (opt) {
			case 'f':
				input_filename = optarg;
                		break;
            		case 'b':
                		buffer_size = atoi(optarg);
                		break;
            		default:
                		fprintf(stderr, "Usage: %s [-f file] [-b size]\n", argv[0]);
                		return 1;
        	}
    	}

	// Figuring out  where input comes from
   	if (input_filename) {
		input_stream = fopen(input_filename, "r");
		if (!input_stream) {
			perror("fopen");
        		return 1;
		}
   	}
   	else {

   		 input_stream = stdin;
	}

	// Creatinge a temporary place to hold text thats read
	char text_buffer[buffer_size];

	//outer loop used from generic template pattern shown in the assignment. The inside tries to read one line at a time until there is no input
	while (!shutdown_flag) {

    		if (fgets(text_buffer, buffer_size, input_stream) == NULL) {
        		break;   // stops if no more input
    		}

    		printf("%s", text_buffer);
	}

	// If opened a file close it unless its stdin 
	if (input_stream != stdin) {
    		fclose(input_stream);
	}

	return 0;
}

