#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string>
#include <cstring>

using namespace std;

int main()
{
    const char* fifo1 = "/tmp/fifo_stage1_to_2";
    const char* fifo3 = "/tmp/fifo_stage3_to_2";

    unlink(fifo1);
    unlink(fifo3);
    if(mkfifo(fifo1, 0666) == -1 || mkfifo(fifo3, 0666) == -1)
    {
        return 1;
    }

    int pipe_s2_to_father[2];
    int pipe_father_to_s1[2];
    int pipe_father_to_s3[2];

    if (pipe(pipe_s2_to_father) == -1 || pipe(pipe_father_to_s1) == -1 || pipe(pipe_father_to_s3) == -1)
    {
        return 1;
    }
    
    const char* file1 = "Books.csv";
    const char* file3 = "Ratings.csv";
    write(pipe_father_to_s1[1], file1, strlen(file1) + 1);
    write(pipe_father_to_s3[1], file3, strlen(file3) + 1);

    close(pipe_father_to_s1[1]);
    close(pipe_father_to_s3[1]);

    string write_fd_str_s2 = to_string(pipe_s2_to_father[1]);
    string read_fd_str_s1 = to_string(pipe_father_to_s1[0]);
    string read_fd_str_s3 = to_string(pipe_father_to_s3[0]);

    cout << "[father] pipes created. forking processes... " << endl;

    pid_t pid1 = fork();
    if (pid1 == 0)
    {
        close(pipe_s2_to_father[0]); close(pipe_s2_to_father[1]);
        execlp("./stage1", "stage1" , read_fd_str_s1.c_str(), (char*)NULL);
        exit(1);
    }

    pid_t pid3 = fork();
    if (pid3 == 0) {
        close(pipe_s2_to_father[0]); close(pipe_s2_to_father[1]);
        execlp("./stage3", "stage3", read_fd_str_s3.c_str(), (char*)NULL);
        exit(1);
    }

    pid_t pid2 = fork();
    if (pid2 == 0) {
        close(pipe_s2_to_father[0]); 
        execlp("./stage2", "stage2", write_fd_str_s2.c_str(), (char*)NULL);
        exit(1);
    }
    close(pipe_father_to_s1[0]);
    close(pipe_father_to_s3[0]);
    close(pipe_s2_to_father[1]); 

    char buffer[1024];
    int nbytes;
    cout << "[Father] Reading results:" << endl;
    while ((nbytes = read(pipe_s2_to_father[0], buffer, sizeof(buffer) - 1)) > 0) {
        buffer[nbytes] = '\0';
        cout << buffer;
    }
    close(pipe_s2_to_father[0]);

    wait(NULL);
    wait(NULL);
    wait(NULL);

    cout << "[Father] All stages completed. Cleaning up..." << endl;

    unlink(fifo1);
    unlink(fifo3);

    return 0;
}
