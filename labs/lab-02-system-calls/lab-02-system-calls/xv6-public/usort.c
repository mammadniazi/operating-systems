#include "types.h"
#include "stat.h"
#include "user.h"
#include "fcntl.h"

#define MAX_FILE_SIZE  4096  
#define MAX_NUM_COUNT  512    

int str_to_int(char *s, int len)
{
  int i = 0, sign = 1, val = 0;

  if(len == 0)
    return 0;

  if(s[0] == '-') {
    sign = -1;
    i = 1;
  }

  for(; i < len; i++) {
    if(s[i] < '0' || s[i] > '9')
      break;
    val = val * 10 + (s[i] - '0');
  }
  return sign * val;
}

int int_to_str(int x, char *buf)
{
  int i = 0, sign = 0;
  char tmp[16];

  if(x == 0) {
    buf[0] = '0';
    buf[1] = '\0';
    return 1;
  }

  if(x < 0) {
    sign = 1;
    x = -x;
  }

  while(x > 0) {
    tmp[i++] = '0' + (x % 10);
    x /= 10;
  }

  int j = 0;
  if(sign)
    buf[j++] = '-';

  while(i > 0) {
    buf[j++] = tmp[--i];
  }

  buf[j] = '\0';
  return j;
}

void bubble_sort(int *a, int n)
{
  int i, j, tmp;
  for(i = 0; i < n; i++) {
    for(j = 0; j < n - 1 - i; j++) {
      if(a[j] > a[j+1]) {
        tmp = a[j];
        a[j] = a[j+1];
        a[j+1] = tmp;
      }
    }
  }
}

int main(int argc, char *argv[])
{
  int start, end;

  start = uptime();
  if(argc != 2){
    printf(2, "usage: usort input_file\n");
    exit();
  }



  char *in_name = argv[1];
  char out_name[64];
  int in_fd, out_fd;
  int i, j = 0;
  int nread;


  char *buf = malloc(MAX_FILE_SIZE);
  char *outbuf = malloc(MAX_FILE_SIZE);
  int *numbers = malloc(MAX_NUM_COUNT * sizeof(int));

  if(!buf || !outbuf || !numbers){
    printf(2, "usort: malloc failed\n");
    exit();
  }

  char prefix[] = "sorted_";
  for(i = 0; prefix[i] != 0; i++)
    out_name[j++] = prefix[i];
  for(i = 0; in_name[i] != 0 && j < sizeof(out_name)-1; i++)
    out_name[j++] = in_name[i];
  out_name[j] = 0;

  in_fd = open(in_name, O_RDONLY);
  if(in_fd < 0){
    printf(2, "usort: cannot open %s\n", in_name);
    exit();
  }

  nread = read(in_fd, buf, MAX_FILE_SIZE - 1);
  if(nread < 0){
    printf(2, "usort: read error\n");
    close(in_fd);
    exit();
  }
  buf[nread] = 0;
  close(in_fd);

  int num_count = 0;
  int num_start = -1;

  for(i = 0; i <= nread; i++) {
    char c = buf[i];
  if((c == '-' || (c >= '0' && c <= '9')) && num_start == -1) {
    num_start = i;
  }

  if((c == ' ' || c == '\n' || c == '\t' || c == 0) && num_start != -1) {
    int len = i - num_start;
    if(len > 0 && num_count < MAX_NUM_COUNT)
      numbers[num_count++] = str_to_int(&buf[num_start], len);
    num_start = -1;
  }
  }

  bubble_sort(numbers, num_count);

  out_fd = open(out_name, O_CREATE | O_WRONLY);
  if(out_fd < 0){
    printf(2, "usort: cannot create %s\n", out_name);
    exit();
  }

  int pos = 0;

  for(i = 0; i < num_count; i++) {
    char tmp[32];
    int len = int_to_str(numbers[i], tmp);

    if(pos + len + 1 >= MAX_FILE_SIZE)
      break;

    int k;
    for(k = 0; k < len; k++)
      outbuf[pos++] = tmp[k];
    outbuf[pos++] = '\n';
  }

  if(write(out_fd, outbuf, pos) != pos){
    printf(2, "usort: write error\n");
  }

  close(out_fd);

  free(buf);
  free(outbuf);
  free(numbers);

  end = uptime();   
  printf(1, "User sort time: %d ticks\n", end - start);

  exit();
}
