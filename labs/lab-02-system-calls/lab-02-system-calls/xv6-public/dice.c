#include "types.h"
#include "stat.h"
#include "user.h"

int main(int argc, char *argv[])
{
  if(argc != 2){
    printf(1, "Usage: dice <number_of_rolls>\n");
    exit();
  }

  int n = atoi(argv[1]);
  if(n >= 15){
    printf(1, "Error: n must be less than 15\n");
    exit();
  }

  setSeed();

  int buf[15];
  
  if(getRandomNumber(n, buf) < 0){
    printf(1, "Error in getRandomNumber syscall\n");
    exit();
  }

  printf(1, "Rolling the dice %d times:\n", n);
  for(int i = 0; i < n; i++){
    int dice_value = (buf[i] % 6) + 1; 
    printf(1, "Roll %d: %d\n", i + 1, dice_value);
  }

  exit();
}
