/***************************
 * mandelMovie.c
 * Gideon Stephenson
 * Creates 50 jpg images at varying speeds given the processor number
 * 11/18/25
 ***************************/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

static void show_help();

int main(int argc, char *argv[]){
    int forks = 1;
    int threads = 1;
    char c;

    while((c = getopt(argc,argv,"n:t:h"))!=-1) {
		switch(c) 
		{
			case 'n':
				forks = atof(optarg);
				break;
            case 't':
                threads = atof(optarg);
                break;
			case 'h':
				show_help();
				exit(1);
				break;
		}
	}

    int running = 0;

    for(int i = 0; i < 50; ++i){
        if(running < forks){
            pid_t pid = fork();
            if(pid == 0){
                char scaleStr[10];
                sprintf(scaleStr, "%f", i * 0.1);

                char threadsStr[10];
                sprintf(threadsStr, "%d", threads);

                char filename[64];
                sprintf(filename, "mandel%d.jpg", i);

                char *args[] = {"./mandel", "-s", scaleStr, "-o", filename, "-t", threadsStr,  NULL};

                execv("./mandel", args);
                exit(1);
            } else if(pid > 0){
                running++;
            }
        }

        if(running == forks){
            while(running > 0){
                wait(NULL);
                running--;
            }
        }
    }

    while(running > 0){
        wait(NULL);
        running--;
    }
    return 0;
}

void show_help(){
    printf("Enter -h for help or -n followed by a number 1-50 for child processes or -t followed by a number 1-20 for threds. Default at 1.\n");
}