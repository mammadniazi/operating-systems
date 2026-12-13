#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <signal.h>      
#include <sys/wait.h>    

#define FILE_NAME ".ghost_session"
#define HISTORY_FILE ".ghost_history"
#define MAX_MSG_SIZE 512

struct msgbuf {
    long mtype;
    char mtext[MAX_MSG_SIZE];
};

int my_strlen(const char *str) {
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}


int my_strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(unsigned char *)s1 - *(unsigned char *)s2;
}

void my_print(const char *str) {
    write(1, str, my_strlen(str));
}

void clear_screen() {
    my_print("\033[2J\033[H");
}

void my_itoa(int num, char *str) {
    int i = 0;
    if (num == 0) {
        str[i++] = '0';
        str[i] = '\0';
        return;
    }
    char temp[32];
    int j = 0;
    while (num > 0) {
        temp[j++] = (num % 10) + '0';
        num /= 10;
    }
    while (j > 0) {
        str[i++] = temp[--j];
    }
    str[i] = '\0';
}

int my_atoi(const char *str) {
    int res = 0;
    for (int i = 0; str[i] != '\0' && str[i] >= '0' && str[i] <= '9'; ++i) {
        res = res * 10 + str[i] - '0';
    }
    return res;
}

void append_to_history(int is_host, const char *msg) {
    int fd = open(HISTORY_FILE, O_WRONLY | O_APPEND | O_CREAT, 0666);
    if (fd != -1) {
        if (is_host) {
            write(fd, "1:", 2);
        } else {
            write(fd, "2:", 2);
        }
        write(fd, msg, my_strlen(msg));
        write(fd, "\n", 1);
        close(fd);
    }
}

int is_burn_msg(const char *msg) {
    if (msg[0] == 'B' && msg[1] == 'U' && msg[2] == 'R' && msg[3] == 'N' && msg[4] == ' ') {
        return 1;
    }
    return 0;
}

int parse_burn(const char *msg, int *seconds, const char **real_msg) {
    if (!is_burn_msg(msg)) return 0;
    
    int i = 5;
    int secs = 0;
    while (msg[i] >= '0' && msg[i] <= '9') {
        secs = secs * 10 + (msg[i] - '0');
        i++;
    }
    
    if (msg[i] == ' ') {
        i++;
    }
    
    *seconds = secs;
    *real_msg = &msg[i];
    return 1;
}

int my_strcmp_history(const char *line, const char *target) {
    if (my_strlen(line) < 2) return 0;
    const char *msg_part = line + 2; 
    int i = 0;
    while (msg_part[i] != '\0' && target[i] != '\0') {
        if (msg_part[i] != target[i]) return 0;
        i++;
    }
    return msg_part[i] == target[i];
}

void remove_from_history(const char* target_msg) {
    char buffer[4096];
    int fd = open(HISTORY_FILE, O_RDONLY);
    if (fd < 0) return;
    
    int bytes_read = read(fd, buffer, sizeof(buffer) - 1);
    close(fd);
    
    if (bytes_read <= 0) return;
    buffer[bytes_read] = '\0';

    fd = open(HISTORY_FILE, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd < 0) return;

    char line[512];
    int line_idx = 0;
    for (int i = 0; i <= bytes_read; i++) {
        if (buffer[i] == '\n' || buffer[i] == '\0') {
            line[line_idx] = '\0';

            if (!my_strcmp_history(line, target_msg)) {
                write(fd, line, line_idx);
                if (buffer[i] == '\n') {
                    write(fd, "\n", 1);
                }
            }
            line_idx = 0;
        } else {
            line[line_idx++] = buffer[i];
        }
    }
    close(fd);
}

void print_history(int is_host) {
    char buffer[4096];
    int fd = open(HISTORY_FILE, O_RDONLY);
    if (fd < 0) return;
    
    int bytes_read = read(fd, buffer, sizeof(buffer) - 1);
    close(fd);
    
    if (bytes_read <= 0) return;
    buffer[bytes_read] = '\0';

    char line[512];
    int line_idx = 0;
    for (int i = 0; i <= bytes_read; i++) {
        if (buffer[i] == '\n' || buffer[i] == '\0') {
            line[line_idx] = '\0';
            if (line_idx >= 2) {
                int sender_is_host = (line[0] == '1');
                if (sender_is_host == is_host) {
                    my_print("You: ");
                } else {
                    my_print("Stranger: ");
                }
                my_print(line + 2);
                my_print("\n");
            }
            line_idx = 0;
        } else {
            line[line_idx++] = buffer[i];
        }
    }
}

int main() {
    int msqid;
    int is_host = 0;
    long send_type, recv_type;

    clear_screen();
    my_print("--- Ghost Chat Room ---\n");

    int fd = open(FILE_NAME, O_CREAT | O_EXCL | O_WRONLY, 0666);

    if (fd != -1) {
        is_host = 1;
        msqid = msgget(IPC_PRIVATE, 0666 | IPC_CREAT);
        
        char id_str[32];
        my_itoa(msqid, id_str);
        write(fd, id_str, my_strlen(id_str));
        close(fd);

        int hist_fd = open(HISTORY_FILE, O_CREAT | O_TRUNC | O_WRONLY, 0666);
        if (hist_fd != -1) {
            close(hist_fd);
        }

        my_print("Waiting for stranger to join...\n");
        send_type = 1; 
        recv_type = 2; 
    } else {
        fd = open(FILE_NAME, O_RDONLY);
        if (fd == -1) {
            my_print("Error: Could not open session file.\n");
            return 1;
        }

        char id_str[32];
        int bytes_read = read(fd, id_str, sizeof(id_str) - 1);
        id_str[bytes_read] = '\0';
        close(fd);

        msqid = my_atoi(id_str);
        my_print("Connected to stranger!\n");
        send_type = 2; 
        recv_type = 1; 
    }

    my_print("-----------------------\n");

    pid_t pid = fork();

    if (pid == -1) {
        my_print("Error: fork failed.\n");
        return 1;
    }

    if (pid == 0) {
        struct msgbuf recv_msg;
        while (1) {
            int bytes = msgrcv(msqid, &recv_msg, MAX_MSG_SIZE, recv_type, 0);
            if (bytes > 0) {
                
                if (my_strcmp(recv_msg.mtext, "EXIT") == 0) {
                    my_print("\033[2K\r[SYSTEM] The other user has left the chat\n");
                    break; 
                }

                int seconds;
                const char* real_msg;
                
                if (parse_burn(recv_msg.mtext, &seconds, &real_msg)) {
                    my_print("\033[2K\rStranger: ");
                    my_print(real_msg);
                    my_print(" \nYou: ");
                    
                    if (fork() == 0) {
                        sleep(seconds);
                        remove_from_history(recv_msg.mtext);
                        clear_screen();
                        my_print("--- Ghost Chat Room ---\n");
                        my_print("-----------------------\n");
                        print_history(is_host);
                        my_print("You: ");
                        _exit(0);
                    }
                } else {
                    my_print("\033[2K\rStranger: ");
                    write(1, recv_msg.mtext, my_strlen(recv_msg.mtext));
                    my_print("\nYou: "); 
                }
            }
        }
        _exit(0); 
    } 
    else {
        struct msgbuf send_msg;
        send_msg.mtype = send_type;

        while (1) {
            my_print("You: ");
            int bytes = read(0, send_msg.mtext, MAX_MSG_SIZE - 1);
            if (bytes > 0) {
                if (send_msg.mtext[bytes - 1] == '\n') {
                    send_msg.mtext[bytes - 1] = '\0';
                    bytes--;
                } else {
                    send_msg.mtext[bytes] = '\0';
                }
                
                if (my_strcmp(send_msg.mtext, "EXIT") == 0) {
                    msgsnd(msqid, &send_msg, bytes + 1, 0);
                    break; 
                }

                append_to_history(is_host, send_msg.mtext);
                
                int seconds;
                const char* real_msg;
                if (parse_burn(send_msg.mtext, &seconds, &real_msg)) {
                    if (fork() == 0) {
                        sleep(seconds);
                        remove_from_history(send_msg.mtext);
                        clear_screen();
                        my_print("--- Ghost Chat Room ---\n");
                        my_print("-----------------------\n");
                        print_history(is_host);
                        my_print("You: ");
                        _exit(0);
                    }
                }
                
                msgsnd(msqid, &send_msg, bytes + 1, 0);
            }
        }
        
        kill(pid, SIGTERM); 
        wait(NULL);         


        if (is_host) {
            unlink(FILE_NAME);     
            unlink(HISTORY_FILE);  
            msgctl(msqid, IPC_RMID, NULL); 
        }
        
        my_print("Chat ended. Resources cleaned up safely.\n");
    }

    return 0;
}
