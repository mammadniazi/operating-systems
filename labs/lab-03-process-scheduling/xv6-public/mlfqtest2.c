#include "types.h"
#include "stat.h"
#include "user.h"

int main(void) {
    printf(1, "Test MLFQ System Calls with 3 Processes\n\n");

    int pid1 = fork();
    if (pid1 == 0) {
        // Child 1
        int pid = getpid();
        printf(1, "Initializing process %d (burst=100, conf=50)\n", pid);
        init_process(pid, 100, 50);
        
        printf(1, "Changing process %d to queue 1\n", pid);
        change_queue(pid, 1);
        
        sleep(50); 
        exit();
    }

    int pid2 = fork();
    if (pid2 == 0) {
        // Child 2
        int pid = getpid();
        printf(1, "Initializing process %d (burst=200, conf=80)\n", pid);
        init_process(pid, 200, 80);
        
        printf(1, "Changing process %d to queue 2\n", pid);
        change_queue(pid, 2);
        
        sleep(50); 
        exit();
    }

    // Parent
    int pid = getpid();
    printf(1, "Initializing process %d (burst=150, conf=60)\n", pid);
    init_process(pid, 150, 60);
    
    printf(1, "Changing process %d to queue 3\n", pid);
    change_queue(pid, 3);
    
    sleep(10); 
    
    printf(1, "\nPrinting info for all 3 processes:\n");
    print_info();

    wait();
    wait();
    
    printf(1, "\nTest finished.\n");
    exit();
}
