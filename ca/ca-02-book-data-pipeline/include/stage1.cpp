#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include <cstdlib>

using namespace std;

int main(int argc, char *argv[]) {
    cout << "[Stage 1] Process started." << endl;

    if (argc < 2) {
        cerr << "Stage 1: Pipe read FD not passed!" << endl;
        return 1;
    }

    int read_fd = atoi(argv[1]);
    char filename[256];
    int nbytes = read(read_fd, filename, sizeof(filename) - 1);
    if (nbytes > 0) {
        filename[nbytes] = '\0';
    }
    close(read_fd);

    int fifo_fd = open("/tmp/fifo_stage1_to_2", O_WRONLY);
    if (fifo_fd == -1) {
        perror("Stage 1: Failed to open FIFO");
        return 1;
    }

    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Stage 1: Cannot open " << filename << endl;
        close(fifo_fd);
        return 1;
    }

    string line, current_book_id = "";
    double sum_price = 0.0;
    int count = 0;

    while (getline(file, line)) {
        if (line.empty()) continue;
        
        stringstream ss(line);
        string book_id_str, price_str;
        
        getline(ss, book_id_str, ',');
        getline(ss, price_str, ',');

        if (book_id_str == "book_id") continue; 
        double price = stod(price_str);

        if (current_book_id == "") {
            current_book_id = book_id_str;
        }

        if (book_id_str != current_book_id) {
            double mean_price = sum_price / count;
            string msg = current_book_id + "," + to_string(mean_price) + "\n";
            write(fifo_fd, msg.c_str(), msg.length());

            current_book_id = book_id_str;
            sum_price = price;
            count = 1;
        } else {
            sum_price += price;
            count++;
        }
    }

    if (count > 0) {
        double mean_price = sum_price / count;
        string msg = current_book_id + "," + to_string(mean_price) + "\n";
        write(fifo_fd, msg.c_str(), msg.length());
    }

    file.close();
    close(fifo_fd);
    cout << "[Stage 1] Finished processing." << endl;
    return 0;
}
