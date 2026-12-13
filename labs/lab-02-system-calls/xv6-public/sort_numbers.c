#include "types.h"
#include "stat.h"
#include "user.h"

int
main(int argc, char *argv[])
{
  int start, end;

  if(argc < 2){
    printf(1, "usage: sort_numbers file\n");
    exit();
  }
  start = uptime();  
  if(sort_numbers(argv[1]) < 0){
    printf(1, "sort_numbers failed\n");
  } else {
    printf(1, "sorting finished\n");
  }
  end = uptime();     
  printf(1, "Kernel sort time: %d ticks\n", end - start);

  exit();
}
