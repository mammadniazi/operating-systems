#include "types.h"
#include "stat.h"
#include "user.h"

int main(int argc, char *argv[]) {
    int i, j;
    
    for (i = 0; i < 5; i++) { 
        if (fork() == 0) {
            int pid = getpid();
            printf(1, "Process %d started.\n", pid);
            for (j = 0; j < 1000000000; j++) {
                asm("nop");
            }
            printf(1, "Process %d finished.\n", pid);
            exit();
        }
    }
    
    for (i = 0; i < 5; i++) {
        wait();
    }
    
    printf(1, "All processes finished.\n");
    exit();
}
