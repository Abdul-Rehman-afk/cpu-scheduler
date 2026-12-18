#include "scheduler.h"



#include <cstdio>

#include <fstream>

#include <iostream>

#include <sstream>

#include <stdexcept>



namespace {



// Runs every algorithm on the processes and prints Gantt charts and metrics.

void runAll(const std::vector<Process>& processes, int quantum, int cost) {

    const char* names[] = {"FCFS", "SJF", "SRTF", "Round Robin",

                           "Priority (non-preemptive)", "Priority (preemptive)", "MLFQ"};

    for (int a = 0; a < 7; a++) {

        const Result r = simulate(processes, static_cast<Algorithm>(a), quantum, cost);

        std::printf("\n=== %s ===\nGantt: ", names[a]);

        for (const Slice& s : r.gantt)

            std::printf("| %s %d-%d ", s.label.c_str(), s.start, s.end);

        std::printf("|\n%-6s %10s %10s %8s %8s\n",

                    "PID", "Completion", "Turnaround", "Waiting", "Response");

        for (const Row& row : r.rows)

            std::printf("%-6s %10d %10d %8d %8d\n", row.pid.c_str(), row.completion,

              row.turnaround, row.waiting, row.response);
        std::printf("Avg waiting %.2f | Avg turnaround %.2f | Avg response %.2f | "
                    "Switches %d | CPU %.1f%%\n",
                    r.avgWaiting, r.avgTurnaround, r.avgResponse, r.switches, r.utilization);
    }
}

// Reads processes from a file: PID arrival burst priority (# starts a comment line).
std::vector<Process> readFile(const char* path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Cannot open input file.");
    std::vector<Process> processes;
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream in(line);
        Process p;
        if (!(in >> p.pid >> p.arrival >> p.burst >> p.priority))
            throw std::runtime_error("Bad input line: " + line);
        processes.push_back(p);
    }
    return processes;
}

// A// Asks the user for the processes, quantum and switch cost.
void interactive() {
    int n = 0;
    std::cout << "Number of processes: ";
    if (!(std::cin >> n) || n < 1) throw std::runtime_error("Enter a number of at least 1.");

    std::vector<Process> processes;
    for (int i = 1; i <= n; i++) {
        Process p;
        std::cout << "Process " << i << " (PID arrival burst priority): ";
        if (!(std::cin >> p.pid >> p.arrival >> p.burst >> p.priority))
            throw std::runtime_error("Bad process entry.");
        processes.push_back(p);
    }
 int quantum = 2, cost = 0;
    std::cout << "Time quantum: ";
    if (!(std::cin >> quantum)) throw std::runtime_error("Bad quantum.");
    std::cout << "Context switch cost: ";
    if (!(std::cin >> cost)) throw std::runtime_error("Bad switch cost.");
    runAll(processes, quantum, cost);
}

}  // namespace

// Usage: ./scheduler                              (enter processes by hand)
//        ./scheduler <input file> [quantum] [switch cost]
int main(int argc, char* argv[]) {
    try {
        if (argc < 2) {
            interactive();
        } else {
            const int quantum = argc > 2 ? std::stoi(argv[2]) : 2;
            const int cost = argc > 3 ? std::stoi(argv[3]) : 0;
            runAll(readFile(argv[1]), quantum, cost);
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
