# System Programming Lab 11 Multiprocessing
## Overview
This implementation runs mandel.c 50 times. It uses execv to do this. When given the arg -n #, it uses that number of child processes. 

## Graph of Data
![File not Found](Graph.png)

## Results
These results show that the more child processes being used, the faster it runs. This pattern decreases exponentially.