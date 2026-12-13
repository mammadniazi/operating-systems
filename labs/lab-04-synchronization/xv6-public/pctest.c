#include "types.h"
#include "stat.h"
#include "user.h"

void producer(int id, int start, int end) {
  for(int i = start; i <= end; i++) {
    while(produce(i) < 0) {
      sleep(1); 
    }
    printf(1, "producer %d produced %d\n", id, i);
  }
  exit();
}

void consumer(int id, int items_to_consume) {
  for(int i = 0; i < items_to_consume; i++) {
    int val;
    while((val = consume()) < 0) {
      sleep(1);
    }
    printf(1, "consumer %d consumed %d\n", id, val);
  }
  exit();
}

int main() {
  printf(1, "Starting Producer-Consumer Test...\n");

  if(fork() == 0) producer(1, 100, 150); // 51 item
  if(fork() == 0) producer(2, 200, 250); // 51 item
  if(fork() == 0) producer(3, 300, 350); // 51 item


  if(fork() == 0) consumer(1, 76);
  if(fork() == 0) consumer(2, 77);

  for(int i = 0; i < 5; i++) {
    wait();
  }

  printf(1, "Test finished.\n");
  exit();
}
