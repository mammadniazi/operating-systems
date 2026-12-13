#include "types.h"
#include "stat.h"
#include "user.h"

void delay(int id) {
    int i, j;
    printf(1, "Process %d is running...\n", id);
    for(i = 0; i < 5000; i++) {
        for(j = 0; j < 10000; j++) {
            asm volatile("nop");
        }
    }
    printf(1, "Process %d finished.\n", id);
}

int main(void) {
    int i;
    int pid;

    printf(1, "Starting FCFS test...\n");

    for(i = 1; i <= 3; i++) {
        pid = fork();
        if(pid == 0) { 
            delay(i);
            exit();
        }
    }

    for(i = 0; i < 3; i++) {
        wait();
    }
    
    printf(1, "Test complete.\n");
    exit();
}
