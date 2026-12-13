#include <iostream>
#include <vector>
#include <deque>
#include <iomanip>
#include <algorithm>

using namespace std;


const int P_CORE_POWER = 2; // P-Core executes 2 units of work per tick
const int E_CORE_POWER = 1; // E-Core executes 1 unit of work per tick
const int Q1_QUANTUM = 2;
const int Q2_QUANTUM = 4;
const int AGING_THRESHOLD = 10;

// Process State 
enum ProcessState {
    READY,
    RUNNING,
    FINISHED
};

//Process Structur
struct Process {
    int pid;
    int arrival_time;
    int burst_time; 

    // Tracking variables
    int remaining_burst_time;
    int wait_time;
    int turnaround_time;
    int response_time;

    // MLFQ and Core specific variables
    int current_queue_level; // 1, 2, or 3
    int quantum_used;        // Ticks used in the current quantum
    int time_in_queue;       // Ticks spent waiting in the current queue for Aging

    // Power consumption tracking
    int p_core_ticks;
    int e_core_ticks;
    
    ProcessState state;

    // Constructor
    Process(int id, int arrival, int burst) : 
        pid(id), arrival_time(arrival), burst_time(burst),
        remaining_burst_time(burst), wait_time(0), turnaround_time(0),
        response_time(-1), current_queue_level(1), quantum_used(0),
        time_in_queue(0), p_core_ticks(0), e_core_ticks(0), state(READY) {}
};

// print final report
void print_report(vector<Process>& processes) {
    sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        return a.pid < b.pid;
    });

    cout << "\nFinal Scheduling Report\n";
    cout << left << setw(5) << "PID"
         << setw(10) << "Arrival"
         << setw(10) << "Burst"
         << setw(10) << "Wait Time"
         << setw(15) << "Response Time"
         << setw(18) << "Turnaround Time"
         << setw(12) << "P-Core Ticks"
         << setw(12) << "E-Core Ticks" << "\n";
    cout << string(100, '-') << "\n";

    for (const auto& p : processes) {
        cout << left << setw(5) << p.pid
             << setw(10) << p.arrival_time
             << setw(10) << p.burst_time
             << setw(10) << p.wait_time
             << setw(15) << p.response_time
             << setw(18) << p.turnaround_time
             << setw(12) << p.p_core_ticks
             << setw(12) << p.e_core_ticks << "\n";
    }
}


int main() {
    // Process List 
    vector<Process> initial_processes;
    initial_processes.emplace_back(1, 0, 7);   // A medium process
    initial_processes.emplace_back(2, 2, 4);   // A short process
    initial_processes.emplace_back(3, 4, 15);  // A long, I/O-like process
    initial_processes.emplace_back(4, 6, 8);   // Another medium process
    initial_processes.emplace_back(5, 8, 2);   // A very short process

    // Queues 
    deque<Process*> q1;
    deque<Process*> q2;
    deque<Process*> q3;
    
    Process* p_core_process = nullptr;
    Process* e_core_process = nullptr;
    
    vector<Process> finished_processes;
    int current_tick = 0;

    cout << "Starting MLFQ Asymmetric Scheduling Simulation...\n\n";


    while (finished_processes.size() < initial_processes.size()) {
        cout << "--- Tick " << current_tick << " ---\n";

        // Step 1: Arrival - Add new processes to Q1
        for (auto& p : initial_processes) {
            if (p.arrival_time == current_tick) {
                cout << "  [Arrival] PID " << p.pid << " arrived, moving to Q1.\n";
                p.current_queue_level = 1;
                q1.push_back(&p);
            }
        }

        // Step 2: Aging & Wait Time Update
        vector<Process*> processes_to_promote;
        
        for (auto* p : q2) {
            p->wait_time++;
            p->time_in_queue++;
            if (p->time_in_queue >= AGING_THRESHOLD) {
                processes_to_promote.push_back(p);
            }
        }
        
        for (auto* p : q3) {
            p->wait_time++;
            p->time_in_queue++;
            if (p->time_in_queue >= AGING_THRESHOLD) {
                processes_to_promote.push_back(p);
            }
        }
        
        for (auto* p : q1) {
            p->wait_time++;
        }

        if (!processes_to_promote.empty()) {
            for (auto* p : processes_to_promote) {
                cout << "  [Aging] PID " << p->pid << " waited for " << p->time_in_queue << " ticks in Q" << p->current_queue_level << ", promoting to Q1.\n";
                
                // Remove from old queue
                if (p->current_queue_level == 2) {
                    q2.erase(remove(q2.begin(), q2.end(), p), q2.end());
                } else if (p->current_queue_level == 3) {
                    q3.erase(remove(q3.begin(), q3.end(), p), q3.end());
                }
                
                // Add to Q1
                p->current_queue_level = 1;
                p->time_in_queue = 0;
                p->quantum_used = 0;
                q1.push_back(p);
            }
        }

        // Step 3: Preemption 
        if (p_core_process != nullptr && p_core_process->current_queue_level == 2 && !q1.empty()) {
            cout << "  [Preemption] P-Core is running a Q2 process (PID " << p_core_process->pid << ") but Q1 has a waiting process.\n";
            cout << "               Returning PID " << p_core_process->pid << " to the *front* of Q2.\n";
            q2.push_front(p_core_process);
            p_core_process->time_in_queue = 0;
            p_core_process = nullptr;
        }

        // Step 4: Allocation
        if (p_core_process == nullptr) {
            if (!q1.empty()) {
                p_core_process = q1.front();
                q1.pop_front();
                cout << "  [Allocation] P-Core takes PID " << p_core_process->pid << " from Q1.\n";
            } else if (!q2.empty()) {
                p_core_process = q2.front();
                q2.pop_front();
                cout << "  [Allocation] P-Core takes PID " << p_core_process->pid << " from Q2.\n";
            }
            
            if (p_core_process != nullptr && p_core_process->response_time == -1) {
                p_core_process->response_time = current_tick - p_core_process->arrival_time;
            }
            
            if (p_core_process != nullptr) {
                p_core_process->time_in_queue = 0;
            }
        }
        
        if (e_core_process == nullptr) {
            if (!q3.empty()) {
                e_core_process = q3.front();
                q3.pop_front();
                cout << "  [Allocation] E-Core takes PID " << e_core_process->pid << " from Q3.\n";
                
                if (e_core_process->response_time == -1) {
                    e_core_process->response_time = current_tick - e_core_process->arrival_time;
                }
                
                e_core_process->time_in_queue = 0;
            }
        }

        // Step 5: Execution
        if (p_core_process != nullptr) {
            cout << "  [Execution] P-Core executing PID " << p_core_process->pid << " (Remaining: " << p_core_process->remaining_burst_time << ").\n";
            p_core_process->remaining_burst_time -= P_CORE_POWER;
            p_core_process->p_core_ticks++;
            p_core_process->quantum_used++;
        } else {
             cout << "  [Execution] P-Core is IDLE.\n";
        }
        
        if (e_core_process != nullptr) {
            cout << "  [Execution] E-Core executing PID " << e_core_process->pid << " (Remaining: " << e_core_process->remaining_burst_time << ").\n";
            e_core_process->remaining_burst_time -= E_CORE_POWER;
            e_core_process->e_core_ticks++;
        } else {
             cout << "  [Execution] E-Core is IDLE.\n";
        }

        // Step 6: Termination / Demotion
        if (p_core_process != nullptr) {
            if (p_core_process->remaining_burst_time <= 0) {
                cout << "  [Termination] PID " << p_core_process->pid << " finished on P-Core.\n";
                p_core_process->state = FINISHED;
                p_core_process->turnaround_time = current_tick + 1 - p_core_process->arrival_time;
                finished_processes.push_back(*p_core_process);
                p_core_process = nullptr;
            } else {
                bool demoted = false;
                if (p_core_process->current_queue_level == 1 && p_core_process->quantum_used >= Q1_QUANTUM) {
                    cout << "  [Demotion] PID " << p_core_process->pid << " used its quantum on Q1. Moving to Q2.\n";
                    p_core_process->current_queue_level = 2;
                    p_core_process->quantum_used = 0;
                    p_core_process->time_in_queue = 0;
                    q2.push_back(p_core_process);
                    demoted = true;
                } else if (p_core_process->current_queue_level == 2 && p_core_process->quantum_used >= Q2_QUANTUM) {
                    cout << "  [Demotion] PID " << p_core_process->pid << " used its quantum on Q2. Moving to Q3.\n";
                    p_core_process->current_queue_level = 3;
                    p_core_process->quantum_used = 0;
                    p_core_process->time_in_queue = 0;
                    q3.push_back(p_core_process);
                    demoted = true;
                }
                
                if (demoted) {
                    p_core_process = nullptr;
                }
            }
        }
        
        // Check E-Core process
        if (e_core_process != nullptr) {
            if (e_core_process->remaining_burst_time <= 0) {
                cout << "  [Termination] PID " << e_core_process->pid << " finished on E-Core.\n";
                e_core_process->state = FINISHED;
                e_core_process->turnaround_time = current_tick + 1 - e_core_process->arrival_time;
                finished_processes.push_back(*e_core_process);
                e_core_process = nullptr;
            }
        }
        
        current_tick++;
        cout << string(30, '-') << "\n\n";
        
        if (current_tick > 100) {
             cout << "Simulation exceeded 100 ticks, stopping.\n";
             break;
        }
    }

    cout << "All processes finished.\n";
    print_report(finished_processes);

    return 0;
}
