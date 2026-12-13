// Console input and output.
// Input is from the keyboard or serial port.
// Output is written to the screen and serial port.

#include "types.h"
#include "defs.h"
#include "param.h"
#include "traps.h"
#include "spinlock.h"
#include "sleeplock.h"
#include "fs.h"
#include "file.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"
#include "x86.h"
#include "kbd.h"

static void consputc(int);

static int panicked = 0;

static struct {
  struct spinlock lock;
  int locking;
} cons;

static void
printint(int xx, int base, int sign)
{
  static char digits[] = "0123456789abcdef";
  char buf[16];
  int i;
  uint x;

  if(sign && (sign = xx < 0))
    x = -xx;
  else
    x = xx;

  i = 0;
  do{
    buf[i++] = digits[x % base];
  }while((x /= base) != 0);

  if(sign)
    buf[i++] = '-';

  while(--i >= 0)
    consputc(buf[i]);
}

void
cprintf(char *fmt, ...)
{
  int i, c, locking;
  uint *argp;
  char *s;

  locking = cons.locking;
  if(locking)
    acquire(&cons.lock);

  if (fmt == 0)
    panic("null fmt");

  argp = (uint*)(void*)(&fmt + 1);
  for(i = 0; (c = fmt[i] & 0xff) != 0; i++){
    if(c != '%'){
      consputc(c);
      continue;
    }
    c = fmt[++i] & 0xff;
    if(c == 0)
      break;
    switch(c){
    case 'd':
      printint(*argp++, 10, 1);
      break;
    case 'x':
    case 'p':
      printint(*argp++, 16, 0);
      break;
    case 's':
      if((s = (char*)*argp++) == 0)
        s = "(null)";
      for(; *s; s++)
        consputc(*s);
      break;
    case '%':
      consputc('%');
      break;
    default:
      consputc('%');
      consputc(c);
      break;
    }
  }

  if(locking)
    release(&cons.lock);
}

void
panic(char *s)
{
  int i;
  uint pcs[10];

  cli();
  cons.locking = 0;
  cprintf("lapicid %d: panic: ", lapicid());
  cprintf(s);
  cprintf("\n");
  getcallerpcs(&s, pcs);
  for(i=0; i<10; i++)
    cprintf(" %p", pcs[i]);
  panicked = 1; 
  for(;;)
    ;
}

#define BACKSPACE 0x100
#define LEFT_ARROW 0X101
#define CRTPORT 0x3d4
static ushort *crt = (ushort*)P2V(0xb8000);

static void
cgaputc(int c)
{
  int pos;
  outb(CRTPORT, 14);
  pos = inb(CRTPORT+1) << 8;
  outb(CRTPORT, 15);
  pos |= inb(CRTPORT+1);

  if(c == '\n')
    pos += 80 - pos%80;
  else if(c == BACKSPACE ){
    if(pos > 0) { --pos; crt[pos] = ' ' | 0x0700; }
  } else if(c == LEFT_ARROW){
    if(pos > 0) --pos;
  } else
    crt[pos++] = (c&0xff) | 0x0700;

  if(pos < 0 || pos > 25*80)
    panic("pos under/overflow");

  if((pos/80) >= 24){
    memmove(crt, crt+80, sizeof(crt[0])*23*80);
    pos -= 80;
    memset(crt+pos, 0, sizeof(crt[0])*(24*80 - pos));
  }

  outb(CRTPORT, 14);
  outb(CRTPORT+1, pos>>8);
  outb(CRTPORT, 15);
  outb(CRTPORT+1, pos);
}

static void
cgaputc_highlight(int c)
{
  int pos;
  outb(CRTPORT, 14);
  pos = inb(CRTPORT+1) << 8;
  outb(CRTPORT, 15);
  pos |= inb(CRTPORT+1);

  if(c == '\n')
    pos += 80 - pos%80;
  else if(c == BACKSPACE ){
    if(pos > 0) { --pos; crt[pos] = ' ' | 0x0700; }
  } else if(c == LEFT_ARROW){
    if(pos > 0) --pos;
  } else
    crt[pos++] = (c&0xff) | 0x7000; // 0x7000 

  if(pos < 0 || pos > 25*80)
    panic("pos under/overflow");

  if((pos/80) >= 24){
    memmove(crt, crt+80, sizeof(crt[0])*23*80);
    pos -= 80;
    memset(crt+pos, 0, sizeof(crt[0])*(24*80 - pos));
  }

  outb(CRTPORT, 14);
  outb(CRTPORT+1, pos>>8);
  outb(CRTPORT, 15);
  outb(CRTPORT+1, pos);
}

void
consputc(int c)
{
  if(panicked){ cli(); for(;;); }
  if(c == BACKSPACE){ uartputc('\b'); uartputc(' '); uartputc('\b'); }
  else if (c == LEFT_ARROW){ uartputc('\b'); }
  else uartputc(c);
  cgaputc(c);
}

void
consputc_highlight(int c)
{
  if(panicked){ cli(); for(;;); }
  if(c == BACKSPACE){ uartputc('\b'); uartputc(' '); uartputc('\b'); }
  else if (c == LEFT_ARROW){ uartputc('\b'); }
  else uartputc(c);
  cgaputc_highlight(c);
}

#define INPUT_BUF 128
struct {
  char buf[INPUT_BUF];
  uint r;
  uint w;
  uint e;
  uint right;
  uint undo_stack[INPUT_BUF];
  uint undo_count;
  int is_selecting;  
  uint select_start;
  uint select_end;
  char clipboard[INPUT_BUF];
  int clipboard_len;
} input;

static void
redraw_line(void)
{
  uint current_pos = input.e - input.right;
  
  for(uint i = input.w; i < current_pos; i++) consputc(LEFT_ARROW);
  
  for(uint i = input.w; i < input.e; i++){
    if(input.is_selecting == 2 && i >= input.select_start && i < input.select_end)
      consputc_highlight(input.buf[i % INPUT_BUF]);
    else
      consputc(input.buf[i % INPUT_BUF]);
  }
  
  consputc(' ');
  consputc(LEFT_ARROW);
  
  for(uint i = 0; i < input.right; i++) consputc(LEFT_ARROW);
}

#define C(x)  ((x)-'@')

void
consoleintr(int (*getc)(void))
{
  int c, doprocdump = 0;

  acquire(&cons.lock);
  while((c = getc()) >= 0){
    switch(c){
    case C('P'):
      doprocdump = 1;
      break;
    case C('U'):  // Kill line.
      while(input.e != input.w && input.buf[(input.e-1) % INPUT_BUF] != '\n'){
        input.e--;
        consputc(BACKSPACE);
      }
      input.right = 0;
      input.undo_count = 0;
      input.is_selecting = 0; 
      break;
        
    case C('S'): 
      if(input.is_selecting == 0){
        input.is_selecting = 1;
        input.select_start = input.e - input.right;
      } else if(input.is_selecting == 1){
        input.select_end = input.e - input.right;
        
        if(input.select_start > input.select_end){
          uint temp = input.select_start;
          input.select_start = input.select_end;
          input.select_end = temp;
        }
        
        if(input.select_start != input.select_end){
          input.is_selecting = 2; 
        } else {
          input.is_selecting = 0; 
        }
        redraw_line(); 
      } else if(input.is_selecting == 2){
        input.is_selecting = 0;
        redraw_line();
      }
      break;  

    case C('H'): case '\x7f':  // Backspace
    case BACKSPACE:            
      if (input.is_selecting == 2) {
        uint len = input.select_end - input.select_start;
        uint start_pos = input.select_start;
        uint end_pos = input.select_end;

        uint old_pos = input.e - input.right;
        for(uint i = input.w; i < old_pos; i++) consputc(LEFT_ARROW);
        
        for(uint i = input.w; i < input.e; i++) consputc(' ');
        
        for(uint i = input.w; i < input.e; i++) consputc(LEFT_ARROW);

        for (uint i = end_pos; i < input.e; i++) {
          input.buf[(i - len) % INPUT_BUF] = input.buf[i % INPUT_BUF];
        }

        input.e -= len;
        input.right = input.e - start_pos;
        input.is_selecting = 0;
        input.undo_count = 0;

        for(uint i = input.w; i < input.e; i++) consputc(input.buf[i % INPUT_BUF]);
        
        for(uint i = 0; i < input.right; i++) consputc(LEFT_ARROW);
      } 
      else if(input.e != input.w && input.e - input.w > input.right){
        uint delete_pos = input.e - input.right - 1;
        
        if(input.is_selecting > 0){
          if(delete_pos < input.select_start) input.select_start--;
          if(input.is_selecting == 2){
            if(delete_pos < input.select_end) input.select_end--;
            if(input.select_start >= input.select_end) input.is_selecting = 0;
          }
        }
        
        if(input.right == 0){
          input.e--;
          if(input.is_selecting == 2) redraw_line(); 
          else consputc(BACKSPACE);
        } else {
          uint pos = input.e - input.right; 
          for(uint i = pos; i < input.e; i++) {
            input.buf[(i - 1) % INPUT_BUF] = input.buf[i % INPUT_BUF];
          }
          input.e--; 
          
          if(input.is_selecting == 2) {
            redraw_line(); 
          } else {
            consputc(BACKSPACE);
            for(uint i = pos - 1; i < input.e; i++) consputc(input.buf[i % INPUT_BUF]);
            consputc(' '); 
            consputc(LEFT_ARROW);
            for(uint i = 0; i < input.right; i++) consputc(LEFT_ARROW);
          }
        }
      }
      break;

    case C('C'):
      if (input.is_selecting == 2) {
        input.clipboard_len = input.select_end - input.select_start;
        for (uint i = 0; i < input.clipboard_len; i++) {
          input.clipboard[i] = input.buf[(input.select_start + i) % INPUT_BUF]; 
        }
      }
      break;

    case C('V'):
      if (input.clipboard_len > 0) {
        uint pos = input.e - input.right;
        
        for(uint i = input.w; i < pos; i++) consputc(LEFT_ARROW);
        for(uint i = input.w; i < input.e; i++) consputc(' ');
        for(uint i = input.w; i < input.e; i++) consputc(LEFT_ARROW);

        if(input.is_selecting == 2) {
            uint len = input.select_end - input.select_start;
            for(uint i = input.select_end; i < input.e; i++) {
                input.buf[(i - len) % INPUT_BUF] = input.buf[i % INPUT_BUF];
            }
            input.e -= len;
            pos = input.select_start; 
            input.right = input.e - pos;
            input.is_selecting = 0;  
        }

        if (input.e - input.w + input.clipboard_len <= INPUT_BUF) {

            for(uint i = input.e; i > pos; i--) {
                input.buf[(i - 1 + input.clipboard_len) % INPUT_BUF] = input.buf[(i - 1) % INPUT_BUF];
            }

            for(uint i = 0; i < input.clipboard_len; i++) {
                input.buf[(pos + i) % INPUT_BUF] = input.clipboard[i];
            }

            input.e += input.clipboard_len;
            input.right = input.e - (pos + input.clipboard_len);
        }

        for(uint i = input.w; i < input.e; i++) {
            consputc(input.buf[i % INPUT_BUF]);
        }

        for(uint i = 0; i < input.right; i++) {
            consputc(LEFT_ARROW);
        }
      }
      break;

    case KEY_LF: // Left Arrow
      if(input.e - input.w > input.right){
        input.right++;
        consputc(LEFT_ARROW);
      }
      break;

    case KEY_RT: // Right Arrow
      if(input.right > 0){
        input.right--; 
        consputc(input.buf[(input.e - input.right -1) % INPUT_BUF]);
      }
      break;
      
    case C('D'): // Jump Word Right
      while(input.right > 0 && input.buf[(input.e - input.right) % INPUT_BUF] != ' '){
        consputc(input.buf[(input.e - input.right) % INPUT_BUF]);
        input.right--;
      }
      while(input.right > 0 && input.buf[(input.e - input.right) % INPUT_BUF] == ' '){
        consputc(input.buf[(input.e - input.right) % INPUT_BUF]);
        input.right--;
      }
      break;

    case C('A'): // Jump Word Left
      while((input.e - input.w > input.right) && input.buf[(input.e - input.right - 1) % INPUT_BUF] == ' '){
        input.right++; 
        consputc(LEFT_ARROW); 
      }
      while((input.e - input.w > input.right) && input.buf[(input.e - input.right - 1) % INPUT_BUF] != ' '){
        input.right++; 
        consputc(LEFT_ARROW); 
      }
      break;
      
    case C('Z'): // Undo
      if(input.undo_count > 0 && input.e > input.w){
        input.undo_count--;
        uint target_pos = input.undo_stack[input.undo_count % INPUT_BUF];
        
        if(target_pos >= input.w && target_pos < input.e){
          if(input.is_selecting > 0){
            if(target_pos < input.select_start) input.select_start--;
            if(input.is_selecting == 2){
              if(target_pos < input.select_end) input.select_end--;
              if(input.select_start >= input.select_end) input.is_selecting = 0;
            }
          }
          
          for(uint i = target_pos; i < input.e - 1; i++){
            input.buf[i % INPUT_BUF] = input.buf[(i + 1) % INPUT_BUF];
          }
          input.e--;
          
          for(uint i = 0; i < input.undo_count; i++){
            if(input.undo_stack[i % INPUT_BUF] > target_pos){
               input.undo_stack[i % INPUT_BUF]--;
            }
          }
          
          if(input.is_selecting == 2) {
            redraw_line(); 
          } else {
            uint chars_on_screen = input.e - input.w + 1;
            for(uint i = 0; i < chars_on_screen - input.right; i++) consputc(BACKSPACE);
            for(uint i = input.w; i < input.e; i++) consputc(input.buf[i % INPUT_BUF]);
            for(uint i = 0; i < input.right; i++) consputc(LEFT_ARROW);
          }
        }
      }
      break;

    default:
      if(c != 0){
        c = (c == '\r') ? '\n' : c;
        
        if (input.is_selecting == 2 && c != '\n') {
            uint pos = input.e - input.right;
            
            for(uint i = input.w; i < pos; i++) consputc(LEFT_ARROW);
            for(uint i = input.w; i < input.e; i++) consputc(' ');
            for(uint i = input.w; i < input.e; i++) consputc(LEFT_ARROW);

            uint len = input.select_end - input.select_start;
            for(uint i = input.select_end; i < input.e; i++) {
                input.buf[(i - len) % INPUT_BUF] = input.buf[i % INPUT_BUF];
            }
            input.e -= len;
            pos = input.select_start; 
            input.right = input.e - pos;
            
            input.is_selecting = 0;
            input.undo_count = 0; 

            for(uint i = input.w; i < pos; i++) {
                consputc(input.buf[i % INPUT_BUF]);
            }
        }

        if(input.e - input.r < INPUT_BUF) {
            if(c != '\n') {
              uint insert_pos = input.e - input.right;

              if(input.is_selecting > 0){
                if(insert_pos <= input.select_start) input.select_start++;
                if(input.is_selecting == 2 && insert_pos <= input.select_end) input.select_end++;
              }
              
              if(input.right > 0) {
                for(uint i = input.e; i > insert_pos; i--){
                  input.buf[i % INPUT_BUF] = input.buf[(i - 1) % INPUT_BUF];
                }
                
                for(uint i = 0; i < input.undo_count; i++){
                  if(input.undo_stack[i % INPUT_BUF] >= insert_pos){
                    input.undo_stack[i % INPUT_BUF]++;
                  }
                }
                
                input.buf[insert_pos % INPUT_BUF] = c;
                input.undo_stack[input.undo_count % INPUT_BUF] = insert_pos;
                input.undo_count++;
                input.e++;
                
                if(input.is_selecting == 2) {
                   redraw_line(); 
                } else {
                   consputc(c);
                   for(uint i = insert_pos + 1; i < input.e; i++){
                     consputc(input.buf[i % INPUT_BUF]); 
                   }
                   for(uint i = 0; i < input.right; i++){
                     consputc(LEFT_ARROW);
                   }
                }
                
              } else {
                input.undo_stack[input.undo_count % INPUT_BUF] = input.e;
                input.undo_count++;
                input.buf[input.e++ % INPUT_BUF] = c;
                
                if(input.is_selecting == 2) redraw_line(); 
                else consputc(c);
              }
            } else {
              input.buf[input.e++ % INPUT_BUF] = c;
              consputc(c);
            }

            if(c == '\n' || input.e == input.r+INPUT_BUF){
              input.right = 0; 
              input.undo_count = 0;  
              input.is_selecting = 0; 
              input.w = input.e;
              wakeup(&input.r);
            }
        }
      }
      break;

    }
  }
  release(&cons.lock);
  if(doprocdump) {
    procdump();
  }
}

int
consoleread(struct inode *ip, char *dst, int n)
{
  uint target;
  int c;

  iunlock(ip);
  target = n;
  acquire(&cons.lock);
  while(n > 0){
    while(input.r == input.w){
      if(myproc()->killed){
        release(&cons.lock);
        ilock(ip);
        return -1;
      }
      sleep(&input.r, &cons.lock);
    }
    c = input.buf[input.r++ % INPUT_BUF];
    
    if(c == C('D')){  
      if(n < target){
        input.r--;
      }
      break;
    }
    
    *dst++ = c;
    --n;
    if(c == '\n')
      break;
  }
  release(&cons.lock);
  ilock(ip);

  return target - n;
}

int
consolewrite(struct inode *ip, char *buf, int n)
{
  int i;
  iunlock(ip);
  acquire(&cons.lock);
  for(i = 0; i < n; i++)
    consputc(buf[i] & 0xff);
  release(&cons.lock);
  ilock(ip);
  return n;
}

void
consoleinit(void)
{
  initlock(&cons.lock, "console");
  devsw[CONSOLE].write = consolewrite;
  devsw[CONSOLE].read = consoleread;
  cons.locking = 1;
  ioapicenable(IRQ_KBD, 0);
}
