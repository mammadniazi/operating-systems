#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// --- Global Variables & Structures ---
typedef struct {
    int account_id;
    double balance;
    pthread_mutex_t lock;
} Account;

Account accounts[2];

// Transfer function with Resource Ordering (Deadlock Fix)
void transfer_safe(Account* from, Account* to, double amount) {
    Account *first_lock, *second_lock;

    // Resource Ordering Strategy: Always lock the smaller account_id first
    if (from->account_id < to->account_id) {
        first_lock = from;
        second_lock = to;
    } else {
        first_lock = to;
        second_lock = from;
    }

    printf("thread %lu attempting to lock Account %d...\n", pthread_self(), first_lock->account_id);
    pthread_mutex_lock(&first_lock->lock);
    printf("thread %lu locked Account %d.\n", pthread_self(), first_lock->account_id);

    // Sleep for 100ms to simulate delay
    usleep(100000);

    printf("thread %lu attempting to lock Account %d...\n", pthread_self(), second_lock->account_id);
    pthread_mutex_lock(&second_lock->lock);
    printf("thread %lu locked Account %d.\n", pthread_self(), second_lock->account_id);

    // Perform transfer
    if (from->balance >= amount) {
        from->balance -= amount;
        to->balance += amount;
        printf("thread %lu successfully transferred %.2f from Account %d to Account %d\n", 
                pthread_self(), amount, from->account_id, to->account_id);
    }

    // Unlock both
    pthread_mutex_unlock(&second_lock->lock);
    pthread_mutex_unlock(&first_lock->lock);
}

// Thread 1: Transfers from Account 0 to Account 1
void* thread_1_routine(void* arg) {
    transfer_safe(&accounts[0], &accounts[1], 50.0);
    return NULL;
}

// Thread 2: Transfers from Account 1 to Account 0
void* thread_2_routine(void* arg) {
    transfer_safe(&accounts[1], &accounts[0], 50.0);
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

    printf("Deadlock Fix using Resource Ordering\n");

    // Create threads
    pthread_create(&t1, NULL, thread_1_routine, NULL);
    pthread_create(&t2, NULL, thread_2_routine, NULL);

    // Join threads
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("transfer complete \nNo Deadlock occurred.\n");
    printf("Account 0 Balance: %.2f\n", accounts[0].balance);
    printf("Account 1 Balance: %.2f\n", accounts[1].balance);

    // Destroy mutexes
    for (int i = 0; i < 2; i++) {
        pthread_mutex_destroy(&accounts[i].lock);
    }

    return 0;
}
