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
    char c;

    while((c = getopt(argc,argv,"n:h"))!=-1) {
		switch(c) 
		{
			case 'n':
				forks = atof(optarg);
				break;
			case 'h':
				show_help();
				exit(1);
				break;
		}
	}

    int running = 0;

    for(int i = 0; i < 50; ++i){
        while(running >= forks){
            wait(NULL);
            running--;
        }
        double scale = i * 0.1;

        pid_t pid = fork();
        if(pid == 0){
            char scaleStr[10];
            sprintf(scaleStr, "%f", scale);

            char filename[64];
            sprintf(filename, "mandel%02d.jpg", i);

            char *args[] = {"./mandel", "-s", scaleStr, "-o", filename, NULL};

            execv("./mandel", args);
            exit(1);
        } else if(pid > 0){
            running++;
        } else {
            exit(1);
        }
    }

    while(running > 0){
        wait(NULL);
        running--;
    }
    return 0;
}

void show_help(){
    printf("Enter -h for help or -n followed by a number 1-50 for child processes. Defaults at 1.\n");
}