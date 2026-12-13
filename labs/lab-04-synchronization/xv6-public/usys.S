#include "syscall.h"
#include "traps.h"

#define SYSCALL(name) \
  .globl name; \
  name: \
    movl $SYS_ ## name, %eax; \
    int $T_SYSCALL; \
    ret

SYSCALL(fork)
SYSCALL(exit)
SYSCALL(wait)
SYSCALL(pipe)
SYSCALL(read)
SYSCALL(write)
SYSCALL(close)
SYSCALL(kill)
SYSCALL(exec)
SYSCALL(open)
SYSCALL(mknod)
SYSCALL(unlink)
SYSCALL(fstat)
SYSCALL(link)
SYSCALL(mkdir)
SYSCALL(chdir)
SYSCALL(dup)
SYSCALL(getpid)
SYSCALL(sbrk)
SYSCALL(sleep)
SYSCALL(uptime)
SYSCALL(getcount)
SYSCALL(getcpucount)
SYSCALL(produce)
SYSCALL(consume)
SYSCALL(rwinit)
SYSCALL(rwacquire_read)
SYSCALL(rwrelease_read)
SYSCALL(rwacquire_write)
SYSCALL(rwrelease_write)
SYSCALL(tlock_init)
SYSCALL(tlock_acquire)
SYSCALL(tlock_release)



