#include "types.h"
#include "x86.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"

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


int
sys_setSeed(void)
{
  struct proc *p = myproc(); 
  uint ticks_val;
  int local_var; 
  uint stack_addr = (uint)&local_var; 

  acquire(&tickslock);
  ticks_val = ticks;
  release(&tickslock);


  p->seed = (ticks_val << 20) ^ (p->pid << 10) ^ (stack_addr & 0x3FF);

  return 0; 
}


int
sys_getRandomNumber(void)
{
  int n;
  int *buf;
  struct proc *p = myproc();

  if(argint(0, &n) < 0 || argptr(1, (void*)&buf, n * sizeof(int)) < 0)
    return -1;

  if(n <= 0 || n >= 15)
    return -1;

  for(int i = 0; i < n; i++) {
    p->seed = (p->seed * 1103515245 + 12345) & 0x7fffffff;
    
    buf[i] = p->seed;
  }

  return 0; 
}


int
sys_process_information(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;

  return process_information(pid);
}
