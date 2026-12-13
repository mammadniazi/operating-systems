#include "types.h"
#include "stat.h"
#include "user.h"

int main(void) {
    int i;
    int pid;

    tlock_init();
    printf(1, "Ticket lock test started\n");

    for(i = 0; i < 5; i++) {
        pid = fork();
        if(pid < 0) {
            printf(1, "fork failed\n");
            exit();
        }
        
        if(pid == 0) {
            sleep(10);
            
            tlock_acquire();
            
            printf(1, "PID %d entered critical section\n", getpid());
            sleep(30);
            
            tlock_release();
            exit();
        }
        
        sleep(5);
    }

    for(i = 0; i < 5; i++) {
        wait();
    }

    printf(1, "Test finished\n");
    exit();
}
