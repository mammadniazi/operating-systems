#include <iostream>
#include <fstream>
#include <string>
#include <unistd.h>
#include <cstdlib>

using namespace std;

int main(int argc, char *argv[]) {
    // گرفتن File Descriptor مربوط به Pipe بدون نام برای ارسال به Father
    if (argc < 2) {
        cerr << "Error: Pipe write FD not passed to Stage 2" << endl;
        return 1;
    }
    int pipe_s2_to_father_write = atoi(argv[1]);

    // باز کردن FIFO ها برای خواندن
    ifstream fifo_stage1("/tmp/fifo_stage1_to_2");
    ifstream fifo_stage3("/tmp/fifo_stage3_to_2");

    if (!fifo_stage1.is_open() || !fifo_stage3.is_open()) {
        cerr << "Error: Stage 2 could not open FIFOs." << endl;
        return 1;
    }

    string line1, line3;
    int id1 = -1, id3 = -1;
    double mean_price = 0, mean_rating = 0;

    if (getline(fifo_stage1, line1)) sscanf(line1.c_str(), "%d,%lf", &id1, &mean_price);
    if (getline(fifo_stage3, line3)) sscanf(line3.c_str(), "%d,%lf", &id3, &mean_rating);

    while (id1 != -1 && id3 != -1) {
        if (id1 == id3) {
            double book_score = 0;
            if (mean_rating != 0) {
                book_score = mean_price / mean_rating;
            }

            string result = to_string(id1) + "," + to_string(book_score) + "\n";
            write(pipe_s2_to_father_write, result.c_str(), result.length());

            id1 = -1; id3 = -1;
            if (getline(fifo_stage1, line1)) sscanf(line1.c_str(), "%d,%lf", &id1, &mean_price);
            if (getline(fifo_stage3, line3)) sscanf(line3.c_str(), "%d,%lf", &id3, &mean_rating);

        } else if (id1 < id3) {
            id1 = -1;
            if (getline(fifo_stage1, line1)) sscanf(line1.c_str(), "%d,%lf", &id1, &mean_price);
        } else {
            id3 = -1;
            if (getline(fifo_stage3, line3)) sscanf(line3.c_str(), "%d,%lf", &id3, &mean_rating);
        }
    }

    fifo_stage1.close();
    fifo_stage3.close();
    close(pipe_s2_to_father_write);

    return 0;
}
