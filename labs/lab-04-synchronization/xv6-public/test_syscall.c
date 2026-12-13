#include "types.h"
#include "stat.h"
#include "user.h"
#include "syscall.h" 
#include "param.h"
#define NUM_CHILDREN 4
#define ITERATIONS 800000
#define MAX_CPUS 8 
void do_syscalls() 
{  
  int i;  
  for (i = 0; i < ITERATIONS; i++) 
  {    
    getpid();
    if(i % 5000 == 0)
      sleep(1);   
  }  
  exit(); 
}
int main() 
{ printf(1, "Number of CPUs: %d\n", NCPU); 
  int i;
  int start_count = getcount(SYS_getpid);  
  if (start_count < 0) 
  {
    printf(1, "Error getting start count\n");
    exit();
      
  }
 
  for (i = 0; i < NUM_CHILDREN; i++) 
  {
      int pid = fork();
      if (pid < 0) 
      {
        printf(1, "Fork failed\n");
        exit();
      }    
      if (pid == 0) 
      {
          do_syscalls();    
      }  
  }
  for (i = 0; i < NUM_CHILDREN; i++) 
  {   
    wait(); 
  }
  for (i = 0; i < NCPU ; i++) 
  {    
    int cpu_count = getcpucount(i, SYS_getpid);    
    if (cpu_count > 0) 
      {
      printf(1, "CPU %d getpid count: %d\n", i, cpu_count);    
      }  
  }
  int end_count = getcount(SYS_getpid);  
  int expected_increase = NUM_CHILDREN * ITERATIONS;  
  int actual_increase = end_count - start_count;
 
  printf(1, "Total getpid count: %d\n", actual_increase);   
  printf(1, "Expected count: %d\n", expected_increase);
  exit();
  }