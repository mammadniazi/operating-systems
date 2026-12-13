#include "types.h"
#include "stat.h"
#include "user.h"

void short_compute() {
    int i, j;
    volatile int sum = 0;
    for(i = 0; i < 100; i++) {
        for(j = 0; j < 100000; j++) {
            sum += j;
        }
    }
    printf(1, "Process 1 (Short Compute) Finished.\n");
    exit();
}

void long_io_compute() {
    int i;
    for(i = 0; i < 15; i++) {
        sleep(10); 
    }
    printf(1, "Process 2 (Long I/O) Finished.\n");
    exit();
}

void mixed_compute() {
    int i, j;
    volatile int sum = 0;
    for(i = 0; i < 50; i++) {
        for(j = 0; j < 50000; j++) {
            sum += j;
        }
        sleep(2); 
    }
    printf(1, "Process 3 (Mixed Compute) Finished.\n");
    exit();
}

int main(int argc, char *argv[]) {
    int pid1, pid2, pid3;

    printf(1, "Starting Scheduling Evaluation Test...\n");

    pid1 = fork();
    if (pid1 == 0) {
        init_process(getpid(), 2, 90); 
        short_compute();
    }

    pid2 = fork();
    if (pid2 == 0) {
        init_process(getpid(), 20, 30); 
        change_queue(getpid(), 2);      
        long_io_compute();
    }

    pid3 = fork();
    if (pid3 == 0) {
        init_process(getpid(), 10, 60);
        change_queue(getpid(), 3);
        mixed_compute();
    }

    
    sleep(30);
    printf(1, "\n--- System State During Execution ---\n");
    print_info();
    printf(1, "-------------------------------------\n\n");

    wait();
    wait();
    wait();

    printf(1, "All processes finished. Evaluation complete.\n");
    exit();
}
