#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>


//for signaling need to include singal.h as well as two handle funnctions  one for sigint and one for sigurs1 that 
//stops the main loop depending on the signal. Both functions were used based off assignment pattern.
#include <signal.h>

volatile sig_atomic_t shutdown_flag = 0;
volatile sig_atomic_t print_stats_flag = 0;

void handle_sigint(int sig) {
    (void)sig;
    shutdown_flag = 1; // tell main loop to stop
}

void handle_sigusr1(int sig) {
    (void)sig;
    print_stats_flag = 1; // tell main loop to print stats
}



int main(int argc, char *argv[]) {

    	// Flags from command line
    	int max_lines = -1;   // -1 = no limit
    	int verbose = 0;
    	int option;



	// Pattern used from assignment description. register signal handlers
	struct sigaction sigint_action;
	sigint_action.sa_handler = handle_sigint;
	sigemptyset(&sigint_action.sa_mask);
	sigint_action.sa_flags = 0;
	sigaction(SIGINT, &sigint_action, NULL);

	struct sigaction sigusr1_action;
	sigusr1_action.sa_handler = handle_sigusr1;
	sigemptyset(&sigusr1_action.sa_mask);
	sigusr1_action.sa_flags = 0;
	sigaction(SIGUSR1, &sigusr1_action, NULL);

    	// Handling -n and -v (copied idea from assignment example)
	while ((option = getopt(argc, argv, "n:v")) != -1) {
        	if (option == 'n') {
            	max_lines = atoi(optarg);
        	}
		else if (option == 'v') {
        		verbose = 1;
        	}
		else{
			fprintf(stderr, "Usage: %s [-n max_lines] [-v]\n", argv[0]);
            		return 1;
        	}
    	}

    	// Buffer to hold incoming data from the pipe
    	char buffer[4096];

	//setting stats up
    	int line_count = 0;
    	int char_count = 0;



	// Main processing loop basedon assignment pattern
	// using verbose which runs quietly or every line thats read based on its int
	while (!shutdown_flag) {

    		// Read next line from stdin
    		if (!fgets(buffer, sizeof(buffer), stdin)) {
        		break;   // EOF or read error
    		}

    		line_count++;
    		char_count += strlen(buffer);

    		if (verbose) {
        		printf("%s", buffer);
    		}

    		if (max_lines != -1 && line_count >= max_lines) {
        		break;
    		}

    		// If sigurs1 is detected then print current stats without stopping
		if (print_stats_flag) {
    			fprintf(stderr, "Line: %d\n", line_count);
    			fprintf(stderr, "Character: %d\n", char_count);
    			print_stats_flag = 0;
		}
	        sleep(1); // this is here so it doestn instantly print everything
	}

    	// Stats go to stderr so they don't mess up the pipe
    	fprintf(stderr, "Lines: %d\n", line_count);
    	fprintf(stderr, "Characters: %d\n", char_count);

    	return 0;
}

