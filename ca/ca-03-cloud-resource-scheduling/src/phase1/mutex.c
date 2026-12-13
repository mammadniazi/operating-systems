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
pthread_mutex_t revenue_lock; 

// Thread function
void* upload_simulation_with_lock(void* arg) {
    for (int i = 0; i < NUM_ITERATIONS; i++) {

        pthread_mutex_lock(&revenue_lock);

        Total_Revenue = Total_Revenue + FEE;

        // Exit critical section
        pthread_mutex_unlock(&revenue_lock);
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];

    if (pthread_mutex_init(&revenue_lock, NULL) != 0) {
        printf("Error initializing mutex\n");
        return 1;
    }

    printf("Race Condition Fix with Mutex\n");
    printf("Num of Threads (N): %d \nIterations per Thread (K): %d\n", NUM_THREADS, NUM_ITERATIONS);

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, upload_simulation_with_lock, NULL);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    //print results
    double expected_revenue = (double)NUM_THREADS * NUM_ITERATIONS * FEE;
    printf("Expected Revenue: %.2f\n", expected_revenue);
    printf("Actual Revenue:   %.2f\n", Total_Revenue);
    printf("---------------------------------------------------\n");

    //Destroy Mutex
    pthread_mutex_destroy(&revenue_lock);

    return 0;
}
