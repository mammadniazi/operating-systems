#include <iostream>
#include <vector>
#include <deque>
#include <iomanip>
#include <algorithm>

using namespace std;

// --- Constants ---
const int P_CORE_POWER = 2; 
const int E_CORE_POWER = 1; 
const int P_CORE_ENERGY = 5; // Watts per tick
const int E_CORE_ENERGY = 1; // Watts per tick
const int Q1_QUANTUM = 2;
const int Q2_QUANTUM = 4;
const int AGING_THRESHOLD = 10;

enum ProcessState { READY, RUNNING, FINISHED };

// --- Process Structure ---
struct Process {
    string pid;
    int arrival_time;
    int burst_time;

    int remaining_burst_time;
    int wait_time;
    int turnaround_time;
    int response_time;

    int current_queue_level; 
    int quantum_used;        
    int time_in_queue;       

    int p_core_ticks;
    int e_core_ticks;
    
    ProcessState state;

    Process(string id, int arrival, int burst) : 
        pid(id), arrival_time(arrival), burst_time(burst),
        remaining_burst_time(burst), wait_time(0), turnaround_time(0),
        response_time(-1), current_queue_level(1), quantum_used(0),
        time_in_queue(0), p_core_ticks(0), e_core_ticks(0), state(READY) {}

    int get_total_energy() const {
        return (p_core_ticks * P_CORE_ENERGY) + (e_core_ticks * E_CORE_ENERGY);
    }
};

// --- Helper function to print final report ---
void print_report(vector<Process>& processes, const string& scenario_name) {
    sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        return a.pid < b.pid;
    });

    cout << "\n    Report: " << scenario_name << " \n";
    cout << left << setw(5) << "PID"
         << setw(10) << "Arrival"
         << setw(10) << "Burst"
         << setw(12) << "Wait Time"
         << setw(15) << "Response"
         << setw(15) << "Turnaround"
         << setw(12) << "P-Ticks"
         << setw(12) << "E-Ticks" 
         << setw(15) << "Total Energy" << "\n";
    cout << string(106, '-') << "\n";

    int total_system_energy = 0;
    for (const auto& p : processes) {
        total_system_energy += p.get_total_energy();
        cout << left << setw(5) << p.pid
             << setw(10) << p.arrival_time
             << setw(10) << p.burst_time
             << setw(12) << p.wait_time
             << setw(15) << p.response_time
             << setw(15) << p.turnaround_time
             << setw(12) << p.p_core_ticks
             << setw(12) << p.e_core_ticks 
             << p.get_total_energy() << " W\n";
    }
    cout << "Total System Energy Consumed: " << total_system_energy << " W\n";
    cout << string(106, '=') << "\n\n";
}

// --- Main Simulation Logic ---
void run_scenario(vector<Process> initial_processes, const string& scenario_name) {
    deque<Process*> q1, q2, q3;
    
    Process* p_core = nullptr;
    Process* e_core1 = nullptr;
    Process* e_core2 = nullptr;
    
    vector<Process> finished_processes;
    int current_tick = 0;

    cout << "Starting " << scenario_name << "...\n";

    while (finished_processes.size() < initial_processes.size()) {
        
        // 1. Arrival
        for (auto& p : initial_processes) {
            if (p.arrival_time == current_tick) {
                p.current_queue_level = 1;
                q1.push_back(&p);
            }
        }

        // 2. Aging
        vector<Process*> processes_to_promote;
        for (auto* p : q2) {
            p->wait_time++;
            p->time_in_queue++;
            if (p->time_in_queue >= AGING_THRESHOLD) processes_to_promote.push_back(p);
        }
        for (auto* p : q3) {
            p->wait_time++;
            p->time_in_queue++;
            if (p->time_in_queue >= AGING_THRESHOLD) processes_to_promote.push_back(p);
        }
        for (auto* p : q1) p->wait_time++;

        for (auto* p : processes_to_promote) {
            if (p->current_queue_level == 2) {
                q2.erase(remove(q2.begin(), q2.end(), p), q2.end());
            } else if (p->current_queue_level == 3) {
                q3.erase(remove(q3.begin(), q3.end(), p), q3.end());
            }
            p->current_queue_level = 1;
            p->time_in_queue = 0;
            p->quantum_used = 0;
            q1.push_back(p);
        }

        // 3. Preemption for P-Core
        if (p_core != nullptr && p_core->current_queue_level == 2 && !q1.empty()) {
            q2.push_front(p_core);
            p_core->time_in_queue = 0;
            p_core = nullptr;
        }

        // 4. Allocation
        // P-Core allocation (Q1 first, then Q2)
        if (p_core == nullptr) {
            if (!q1.empty()) {
                p_core = q1.front(); q1.pop_front();
            } else if (!q2.empty()) {
                p_core = q2.front(); q2.pop_front();
            }
            if (p_core != nullptr) {
                if (p_core->response_time == -1) p_core->response_time = current_tick - p_core->arrival_time;
                p_core->time_in_queue = 0;
            }
        }
        
        // E-Core 1 allocation (Q2 first, then Q3)
        if (e_core1 == nullptr) {
            if (!q2.empty()) {
                e_core1 = q2.front(); q2.pop_front();
            } else if (!q3.empty()) {
                e_core1 = q3.front(); q3.pop_front();
            }
            if (e_core1 != nullptr) {
                if (e_core1->response_time == -1) e_core1->response_time = current_tick - e_core1->arrival_time;
                e_core1->time_in_queue = 0;
            }
        }

        // E-Core 2 allocation (Q2 first, then Q3)
        if (e_core2 == nullptr) {
            if (!q2.empty()) {
                e_core2 = q2.front(); q2.pop_front();
            } else if (!q3.empty()) {
                e_core2 = q3.front(); q3.pop_front();
            }
            if (e_core2 != nullptr) {
                if (e_core2->response_time == -1) e_core2->response_time = current_tick - e_core2->arrival_time;
                e_core2->time_in_queue = 0;
            }
        }

        // 5. Execution
        if (p_core != nullptr) {
            p_core->remaining_burst_time -= P_CORE_POWER;
            p_core->p_core_ticks++;
            p_core->quantum_used++;
        }
        if (e_core1 != nullptr) {
            e_core1->remaining_burst_time -= E_CORE_POWER;
            e_core1->e_core_ticks++;
            e_core1->quantum_used++;
        }
        if (e_core2 != nullptr) {
            e_core2->remaining_burst_time -= E_CORE_POWER;
            e_core2->e_core_ticks++;
            e_core2->quantum_used++;
        }

        // 6. Termination / Demotion
        // Handle P-Core
        if (p_core != nullptr) {
            if (p_core->remaining_burst_time <= 0) {
                p_core->state = FINISHED;
                p_core->turnaround_time = current_tick + 1 - p_core->arrival_time;
                finished_processes.push_back(*p_core);
                p_core = nullptr;
            } else {
                if (p_core->current_queue_level == 1 && p_core->quantum_used >= Q1_QUANTUM) {
                    p_core->current_queue_level = 2; p_core->quantum_used = 0; p_core->time_in_queue = 0;
                    q2.push_back(p_core); p_core = nullptr;
                } else if (p_core->current_queue_level == 2 && p_core->quantum_used >= Q2_QUANTUM) {
                    p_core->current_queue_level = 3; p_core->quantum_used = 0; p_core->time_in_queue = 0;
                    q3.push_back(p_core); p_core = nullptr;
                }
            }
        }
        
        // Handle E-Core 1
        if (e_core1 != nullptr) {
            if (e_core1->remaining_burst_time <= 0) {
                e_core1->state = FINISHED;
                e_core1->turnaround_time = current_tick + 1 - e_core1->arrival_time;
                finished_processes.push_back(*e_core1);
                e_core1 = nullptr;
            } else {
                if (e_core1->current_queue_level == 2 && e_core1->quantum_used >= Q2_QUANTUM) {
                    e_core1->current_queue_level = 3; e_core1->quantum_used = 0; e_core1->time_in_queue = 0;
                    q3.push_back(e_core1); e_core1 = nullptr;
                }
                // E-Core doesn't demote Q3 processes, they stay there.
            }
        }

        // Handle E-Core 2
        if (e_core2 != nullptr) {
            if (e_core2->remaining_burst_time <= 0) {
                e_core2->state = FINISHED;
                e_core2->turnaround_time = current_tick + 1 - e_core2->arrival_time;
                finished_processes.push_back(*e_core2);
                e_core2 = nullptr;
            } else {
                if (e_core2->current_queue_level == 2 && e_core2->quantum_used >= Q2_QUANTUM) {
                    e_core2->current_queue_level = 3; e_core2->quantum_used = 0; e_core2->time_in_queue = 0;
                    q3.push_back(e_core2); e_core2 = nullptr;
                }
            }
        }
        
        current_tick++;
        if (current_tick > 200) { cout << "Safety limit reached.\n"; break; } // Prevent infinite loop in worst case
    }

    print_report(finished_processes, scenario_name);
}

int main() {
    // --- Scenario 1: Base & Interactive ---
    vector<Process> s1 = {
        Process("P1", 0, 10),
        Process("P2", 0, 12),
        Process("P3", 1, 2)
    };
    run_scenario(s1, "Scenario 1: Base & Interactive");

    // --- Scenario 2: Heavy CPU & Starvation (Aging Check) ---
    vector<Process> s2 = {
        Process("P1", 0, 20),
        Process("P2", 2, 25),
        Process("P3", 5, 5)
    };
    run_scenario(s2, "Scenario 2: Heavy CPU & Starvation");

    // --- Scenario 3: Intermittent Arrivals (Preemption & Idle Checks) ---
    vector<Process> s3 = {
        Process("P1", 0, 8),
        Process("P2", 3, 15),
        Process("P3", 10, 6),
        Process("P4", 12, 3)
    };
    run_scenario(s3, "Scenario 3: Intermittent Arrivals");

    return 0;
}
