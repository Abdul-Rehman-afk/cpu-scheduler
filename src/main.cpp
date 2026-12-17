#include "scheduler.h"



#include <cstdio>

#include <fstream>

#include <iostream>

#include <sstream>

#include <stdexcept>



// Usage: ./scheduler <input file> [quantum] [switch cost]

// Input lines: PID arrival burst priority   (lines starting with # are ignored)

int main(int argc, char* argv[]) {

    if (argc < 2) {

        std::cerr << "Usage: " << argv[0] << " <input file> [quantum] [switch cost]\n";

        return 1;

    }

    try {

        std::ifstream file(argv[1]);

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
 const int quantum = argc > 2 ? std::stoi(argv[2]) : 2;
        const int cost = argc > 3 ? std::stoi(argv[3]) : 0;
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
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
