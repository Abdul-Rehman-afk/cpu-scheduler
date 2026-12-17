
#pragma once

#include <string>

#include <vector>



// Lower priority number means higher priority.

struct Process {

    std::string pid;

    int arrival;

    int burst;

    int priority;

};



enum class Algorithm { FCFS, SJF, SRTF, RoundRobin, PriorityNP, PriorityP, MLFQ };



// One block of the Gantt chart. label is a PID, "Idle" or "CS".

struct Slice {

    std::string label;

    int start;

    int end;

};



// Statistics for one process.

struct Row {

    std::string pid;

    int completion;

    int turnaround;

    int waiting;

    int response;

};



struct Result {

    std::vector<Slice> gantt;

    std::vector<Row> rows;

    int switches = 0;

    double avgWaiting = 0;

    double avgTurnaround = 0;

    double avgResponse = 0;

    double utilization = 0;

};



Result simulate(const std::vector<Process>& processes, Algorithm algorithm,

                int quantum = 2, int switchCost = 0);

