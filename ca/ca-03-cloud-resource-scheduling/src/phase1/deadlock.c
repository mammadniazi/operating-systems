#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h> 

//Structures
typedef struct {
    int account_id;
    double balance;
    pthread_mutex_t lock;
} Account;

Account accounts[2];

// Transfer Deadlock
void transfer_deadlock(Account* from, Account* to, double amount) {
    printf("thread %lu attempting to lock Account %d...\n", pthread_self(), from->account_id);
    pthread_mutex_lock(&from->lock);
    printf("thread %lu locked Account %d.\n", pthread_self(), from->account_id);

    // Sleep for 100ms 
    usleep(100000); 

    printf("thread %lu attempting to lock Account %d...\n", pthread_self(), to->account_id);
    pthread_mutex_lock(&to->lock);
    printf("thread %lu locked Account %d.\n", pthread_self(), to->account_id);

    // Perform transfer
    if (from->balance >= amount) {
        from->balance -= amount;
        to->balance += amount;
        printf("thread %lu successfully transferred %.2f\n", pthread_self(), amount);
    }

    // Unlock both
    pthread_mutex_unlock(&to->lock);
    pthread_mutex_unlock(&from->lock);
}

// Thread 1: Transfers from Account 0 to Account 1
void* thread_1_routine(void* arg) {
    transfer_deadlock(&accounts[0], &accounts[1], 50.0);
    return NULL;
}

// Thread 2: Transfers from Account 1 to Account 0
void* thread_2_routine(void* arg) {
    transfer_deadlock(&accounts[1], &accounts[0], 50.0);
    return NULL;
}

int main() {
    pthread_t t1, t2;

    // Initialize accounts
    for (int i = 0; i < 2; i++) {
        accounts[i].account_id = i;
        accounts[i].balance = 1000.0;
        pthread_mutex_init(&accounts[i].lock, NULL);
    }

    printf("Deadlock Simulation\n");

    // Create threads
    pthread_create(&t1, NULL, thread_1_routine, NULL);
    pthread_create(&t2, NULL, thread_2_routine, NULL);

    // Join threads
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Transfer complete \n");

    return 0;
}
