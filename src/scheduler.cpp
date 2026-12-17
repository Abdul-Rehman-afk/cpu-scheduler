#include "scheduler.h"



#include <algorithm>

#include <deque>

#include <stdexcept>



namespace {



// Simulation state of one process.

struct Task {

    Process p;

    int remaining;

    int firstRun = -1;

    int finish = -1;

    int level = 0;  // MLFQ queue: 0 is the highest

};



// Smaller value runs first. Equal values keep queue order.

bool before(const Task& a, const Task& b, Algorithm algorithm) {

    int x = 0, y = 0;

    switch (algorithm) {

        case Algorithm::SJF:        x = a.p.burst;    y = b.p.burst;    break;

        case Algorithm::SRTF:       x = a.remaining;  y = b.remaining;  break;

        case Algorithm::PriorityNP:

        case Algorithm::PriorityP:  x = a.p.priority; y = b.p.priority; break;

        case Algorithm::MLFQ:       return a.level < b.level;

        default:                    return false;  // FCFS, Round Robin

    }

    return x != y ? x < y : a.p.arrival < b.p.arrival;

}



}  // namespace



Result simulate(const std::vector<Process>& processes, Algorithm algorithm,
                int quantum, int switchCost) {
    if (processes.empty()) throw std::invalid_argument("Add at least one process.");
    if (quantum < 1 || switchCost < 0)
        throw std::invalid_argument("Quantum must be >= 1 and switch cost >= 0.");

    std::vector<Task> tasks;
    for (const Process& p : processes) {
        if (p.arrival < 0 || p.burst < 1)
            throw std::invalid_argument("Arrival must be >= 0 and burst >= 1.");
        tasks.push_back({p, p.burst});
    }

    std::vector<Task*> pending;
    for (Task& t : tasks) pending.push_back(&t);
    std::stable_sort(pending.begin(), pending.end(),
                     [](const Task* a, const Task* b) { return a->p.arrival < b->p.arrival; });

    Result result;
    std::deque<Task*> ready;
    std::size_t next = 0, done = 0;
    int time = 0, used = 0;
    Task* running = nullptr;
    Task* last = nullptr;

    auto admit = [&] {
                while (next < pending.size() && pending[next]->p.arrival <= time)
            ready.push_back(pending[next++]);
    };
    auto record = [&](const std::string& label) {
        if (!result.gantt.empty() && result.gantt.back().label == label)
            result.gantt.back().end++;
        else
            result.gantt.push_back({label, time, time + 1});
        time++;
    };
    auto best = [&] {
        return std::min_element(ready.begin(), ready.end(), [&](const Task* a, const Task* b) {
            return before(*a, *b, algorithm);
        });
    };

    while (done < tasks.size()) {
        admit();
        if (running == nullptr) {
            if (ready.empty()) {
                record("Idle");
                continue;
            }
            auto it = best();
            running = *it;
            ready.erase(it);
            used = 0;
            if (last != nullptr && last != running) {
                result.switches++;
                for (int i = 0; i < switchCost; i++) record("CS");
            }
            last = running;
        }


        if (running->firstRun < 0) running->firstRun = time;
        record(running->p.pid);
        running->remaining--;
        used++;
        admit();  // new arrivals join the queue before a preempted process

        // MLFQ: level 0 gets quantum, level 1 gets twice that, level 2 is FCFS.
        const bool expired =
            (algorithm == Algorithm::RoundRobin && used == quantum) ||
            (algorithm == Algorithm::MLFQ && running->level < 2 &&
             used == quantum * (running->level + 1));
  if (running->remaining == 0) {
            running->finish = time;
            done++;
            running = nullptr;
        } else if (expired) {
            if (algorithm == Algorithm::MLFQ) running->level++;
            ready.push_back(running);
            running = nullptr;
        } else if (!ready.empty()) {
            const Task& top = **best();
            const bool preempt =
                (algorithm == Algorithm::SRTF && top.remaining < running->remaining) ||
                (algorithm == Algorithm::PriorityP && top.p.priority < running->p.priority) ||
                (algorithm == Algorithm::MLFQ && top.level < running->level);
            if (preempt) {
                ready.push_back(running);
                running = nullptr;
            }
        }
    }
    int totalBurst = 0;
    for (const Task& t : tasks) {
        const int turnaround = t.finish - t.p.arrival;
        const Row row{t.p.pid, t.finish, turnaround, turnaround - t.p.burst,
                      t.firstRun - t.p.arrival};
        result.rows.push_back(row);
        result.avgWaiting += row.waiting;
        result.avgTurnaround += row.turnaround;
        result.avgResponse += row.response;
        totalBurst += t.p.burst;
    }
  const double n = static_cast<double>(tasks.size());
    result.avgWaiting /= n;
    result.avgTurnaround /= n;
    result.avgResponse /= n;
    result.utilization = 100.0 * totalBurst / time;
    return result;
}
