#include "types.h"
#include "stat.h"
#include "user.h"

int main(void) {
    int pid1, pid2;

    //printf(1, "Creating process tree...\n");

    pid1 = fork();

    if (pid1 == 0) {
        int gc1, gc2;
        
        gc1 = fork();
        if (gc1 == 0) {
            sleep(200); 
            exit();
        }

        gc2 = fork();
        if (gc2 == 0) {
            sleep(200);
            exit();
        }

        sleep(50); 
        
        //printf(1, "\n--- Process Information for Middle Node (PID: %d) ---\n", getpid());
        process_information(getpid());
        //printf(1, "---------------------------------------------------\n\n");

        wait();
        wait();
        exit();

    } else {
        pid2 = fork();
        
        if (pid2 == 0) {
            sleep(200);
            exit();
        }

        wait();
        wait();
    }

    //printf(1, "Test finished.\n");
    exit();
}
