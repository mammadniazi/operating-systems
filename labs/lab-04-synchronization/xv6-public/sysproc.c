#include "types.h"
#include "x86.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"
#include "syscall.h"
#include "spinlock.h"

#define BUFFER_SIZE 10

struct {
  struct spinlock lock;
  int buffer[BUFFER_SIZE];
  int count;
  int head;
  int tail;
} pc_buffer;

extern int syscall_counts[NCPU][23];
struct rwlock test_rwlock;
struct ticketlock test_tlock;



int
sys_fork(void)
{
  return fork();
}

int
sys_exit(void)
{
  exit();
  return 0;  // not reached
}

int
sys_wait(void)
{
  return wait();
}

int
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

int
sys_getpid(void)
{
  return myproc()->pid;
}

int
sys_sbrk(void)
{
  int addr;
  int n;

  if(argint(0, &n) < 0)
    return -1;
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

int
sys_sleep(void)
{
  int n;
  uint ticks0;

  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

// return how many clock tick interrupts have occurred
// since start.
int
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}
/*
int
sys_getcount(void)
{
  int syscall_num;
  int count;
  
  if(argint(0, &syscall_num) < 0)
    return -1;
    
  extern int syscall_counts[];
  extern struct spinlock syscall_count_lock;
  
  acquire(&syscall_count_lock);
  count = syscall_counts[syscall_num];
  release(&syscall_count_lock);
  
  return count;
}
*/


int
sys_getcount(void)
{
  int sys_num;
  argint(0, &sys_num); 
  
  if (sys_num < 0 || sys_num >= 23)
    return -1;

  uint total = 0;
  for (int i = 0; i < NCPU; i++) {
    total += syscall_counts[i][sys_num];
  }
  return total;
}


int
sys_getcpucount(void)
{
  int cpu_id, sys_num;
  argint(0, &cpu_id);
  argint(1, &sys_num);

  if (sys_num < 0 || sys_num >= 23 || cpu_id < 0 || cpu_id >= NCPU)
    return -1;

  return syscall_counts[cpu_id][sys_num];
}



/* بخش دوم قسمت یک

int sys_produce(void) {
  int item;
  

  if(argint(0, &item) < 0)
    return -1;

  acquire(&pc_buffer.lock); 

  if(pc_buffer.count == BUFFER_SIZE) {

    release(&pc_buffer.lock); 
    return -1; 
  }


  pc_buffer.buffer[pc_buffer.head] = item;
  pc_buffer.head = (pc_buffer.head + 1) % BUFFER_SIZE;
  pc_buffer.count++;

  release(&pc_buffer.lock); 
  return 0; 
}

int sys_consume(void) {
  int item;

  acquire(&pc_buffer.lock); 

  if(pc_buffer.count == 0) {

    release(&pc_buffer.lock); 
    return -1;
  }

 
  item = pc_buffer.buffer[pc_buffer.tail];
  pc_buffer.tail = (pc_buffer.tail + 1) % BUFFER_SIZE;
  pc_buffer.count--;

  release(&pc_buffer.lock); 
  return item; 
}

void pcinit(void) {
  initlock(&pc_buffer.lock, "pc_buffer");
}

*/

// بخس دوم قسمت 2
int sys_produce(void) {
  int item;
  
  if(argint(0, &item) < 0)
    return -1;

  acquire(&pc_buffer.lock); 

  while(pc_buffer.count == BUFFER_SIZE) {
    sleep(&pc_buffer.head, &pc_buffer.lock);
  }

  pc_buffer.buffer[pc_buffer.head] = item;
  pc_buffer.head = (pc_buffer.head + 1) % BUFFER_SIZE;
  pc_buffer.count++;

  wakeup(&pc_buffer.tail);

  release(&pc_buffer.lock); 
  return 0; 
}

int sys_consume(void) {
  int item;

  acquire(&pc_buffer.lock); 

  while(pc_buffer.count == 0) {
    sleep(&pc_buffer.tail, &pc_buffer.lock);
  }
 
  item = pc_buffer.buffer[pc_buffer.tail];
  pc_buffer.tail = (pc_buffer.tail + 1) % BUFFER_SIZE;
  pc_buffer.count--;

  wakeup(&pc_buffer.head);

  release(&pc_buffer.lock); 
  return item; 
}

void pcinit(void) {
  initlock(&pc_buffer.lock, "pc_buffer");
}




int sys_rwinit(void) {
  rwlock_init(&test_rwlock);
  return 0;
}

int sys_rwacquire_read(void) {
  rwlock_acquire_read(&test_rwlock);
  return 0;
}

int sys_rwrelease_read(void) {
  rwlock_release_read(&test_rwlock);
  return 0;
}

int sys_rwacquire_write(void) {
  rwlock_acquire_write(&test_rwlock);
  return 0;
}

int sys_rwrelease_write(void) {
  rwlock_release_write(&test_rwlock);
  return 0;
}



int sys_tlock_init(void) {
  ticketlock_init(&test_tlock, "test_tlock");
  return 0;
}

int sys_tlock_acquire(void) {
  ticketlock_acquire(&test_tlock);
  return 0;
}

int sys_tlock_release(void) {
  ticketlock_release(&test_tlock);
  return 0;
}
