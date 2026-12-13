#include "types.h"
#include "stat.h"
#include "user.h"

void heavy_task() {
    volatile int i, j;
    // حلقه‌ها بسیار بزرگتر شده‌اند تا پردازه ثانیه‌ها درگیر باشد
    for(i = 0; i < 5000; i++) { 
        for(j = 0; j < 1000000; j++) {
            asm volatile("nop"); // جلوگیری از حذف حلقه توسط کامپایلر
        }
    }
}

int main(int argc, char *argv[]) {
    int n = 15; // ایجاد ۱۵ پردازه برای ایجاد ترافیک شدید
    int i;

    printf(1, "Starting MLFQ test with %d processes...\n", n);

    for(i = 0; i < n; i++) {
        int pid = fork();
        if(pid < 0) {
            printf(1, "Fork failed\n");
            exit();
        } else if(pid == 0) {
            heavy_task();
            printf(1, "Process %d finished.\n", getpid());
            exit();
        }
    }

    // منتظر ماندن پدر برای اتمام همه فرزندان
    for(i = 0; i < n; i++) {
        wait();
    }

    printf(1, "MLFQ test completed.\n");
    exit();
}
