#include "types.h"
#include "stat.h"
#include "user.h"

void reader(int id, int delay_before, int duration) {
    if (delay_before > 0) {
        sleep(delay_before);
    }
    printf(1, "Reader %d requesting\n", id);
    rwacquire_read();
    printf(1, "Reader %d entered\n", id);
    sleep(duration);
    printf(1, "Reader %d leaving\n", id);
    rwrelease_read();
    exit();
}

void writer(int id, int delay_before, int duration) {
    if (delay_before > 0) {
        sleep(delay_before);
    }
    printf(1, "Writer %d requesting\n", id);
    rwacquire_write();
    printf(1, "Writer %d entered\n", id);
    sleep(duration);
    printf(1, "Writer %d leaving\n", id);
    rwrelease_write();
    exit();
}

int main(void) {
    rwinit();
    printf(1, "Starting RWLock Test\n");

    if(fork() == 0) reader(1, 0, 100);
    if(fork() == 0) reader(2, 0, 100);

    if(fork() == 0) writer(1, 20, 50);

    if(fork() == 0) reader(3, 40, 20);
    if(fork() == 0) reader(4, 40, 20);

    for(int i = 0; i < 5; i++) {
        wait();
    }
    
    printf(1, "Test Finished\n");
    exit();
}
