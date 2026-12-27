#include <algorithm>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <vector>

struct Process { int id; int arrival; int burst; };
struct Segment { int id; int start; int end; };
struct Stats { int id; int start; int completion; int waiting; int turnaround; int response; };
struct Result { std::vector<Segment> timeline; std::vector<Stats> processes; };

Result scheduleRoundRobin(const std::vector<Process> &processes, int quantum)
{
    if (quantum <= 0) throw std::invalid_argument("quantum must be positive");
    const std::size_t size = processes.size();
    std::vector<int> order(size), remaining(size), starts(size, -1), completion(size, 0);
    for (std::size_t i = 0; i < size; ++i)
    {
        if (processes[i].arrival < 0 || processes[i].burst <= 0)
            throw std::invalid_argument("invalid arrival or burst");
        order[i] = static_cast<int>(i);
        remaining[i] = processes[i].burst;
    }
    for (std::size_t i = 0; i < size; ++i)
        for (std::size_t j = i + 1; j < size; ++j)
            if (processes[order[j]].arrival < processes[order[i]].arrival)
                std::swap(order[i], order[j]);

    std::queue<int> ready;
    Result result;
    int time = 0, next = 0;
    std::size_t finished = 0;
    while (finished < size)
    {
        if (ready.empty() && next < static_cast<int>(size) && time < processes[order[next]].arrival)
        {
            result.timeline.push_back({-1, time, processes[order[next]].arrival});
            time = processes[order[next]].arrival;
        }
        while (next < static_cast<int>(size) && processes[order[next]].arrival <= time)
            ready.push(order[next++]);
        int index = ready.front();
        ready.pop();
        if (starts[index] < 0) starts[index] = time;
        int duration = std::min(quantum, remaining[index]);
        result.timeline.push_back({processes[index].id, time, time + duration});
        time += duration;
        remaining[index] -= duration;
        while (next < static_cast<int>(size) && processes[order[next]].arrival <= time)
            ready.push(order[next++]);
        if (remaining[index] > 0) ready.push(index);
        else
        {
            completion[index] = time;
            ++finished;
        }
    }
    for (std::size_t i = 0; i < size; ++i)
    {
        int turnaround = completion[i] - processes[i].arrival;
        result.processes.push_back({processes[i].id, starts[i], completion[i],
                                    turnaround - processes[i].burst, turnaround,
                                    starts[i] - processes[i].arrival});
    }
    return result;
}

int main()
{
    Result result = scheduleRoundRobin({{1, 0, 5}, {2, 1, 3}, {3, 2, 1}}, 2);
    for (const Segment &slice : result.timeline)
        std::cout << (slice.id < 0 ? "idle" : "P" + std::to_string(slice.id))
                  << "[" << slice.start << "," << slice.end << ") ";
    std::cout << '\n';
}
