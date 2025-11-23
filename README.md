# System Programming Lab 11 Multiprocessing
## Overview
This implementation runs mandel.c 50 times. It uses execv to do this. When given the arg -n #, it uses that number of child processes. 

## Graph of Data
![File not Found](Graph.png)

## Results
These results show that the more child processes being used, the faster it runs. This pattern decreases exponentially.

# Lab 12

## Overview
This implentation is the same as lab 11, but it uses multithreading to create the images to increase speed. The program is run with -t to alter the number of threads.

## Data Table
![File not Found](Table.png)
In this table the top row is the processes, and the leftmost column is the threads.

## Results
Using child processes seems to change the runtime the most. This is probably because the children are doing more than the threads, so more children will increase the speed greatly. The optimal runtime seemed to be with 20 processes and 10 threads, though it was only less than a second faster than many other combinations in the same reagion.

