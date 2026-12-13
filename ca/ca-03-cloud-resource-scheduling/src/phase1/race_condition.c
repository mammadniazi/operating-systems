#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10      // Number of threads (N)
#define NUM_ITERATIONS 100000 // Iterations per thread (K)
#define FEE 100             // Fee added in each iteration

typedef struct {
    int account_id;
    double balance;
    pthread_mutex_t lock;
} Account;

double Total_Revenue = 0.0;

// Thread function
void* upload_simulation_no_lock(void* arg) {
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        // Non-atomic Read-Modify-Write operation
        Total_Revenue = Total_Revenue + FEE;
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];

    printf(" Race Condition Simulation without lock \n");
    printf("Num of Threads: %d \nIterations per Thread: %d\n", NUM_THREADS, NUM_ITERATIONS);

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, upload_simulation_no_lock, NULL);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }


    double expected_revenue = (double)NUM_THREADS * NUM_ITERATIONS * FEE;
    printf("Expected Revenue: %.2f\n", expected_revenue);
    printf("Actual Revenue:   %.2f\n", Total_Revenue);
    printf("---------------------------------------------------\n\n");

    return 0;
}
