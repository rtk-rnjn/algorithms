#include <iostream>
#include <stdexcept>
#include <vector>

struct Process { int id; int arrival; int burst; double weight; };
struct Segment { int id; int start; int end; };
struct Stats { int id; int start; int completion; int waiting; int turnaround; int response; };
struct Result { std::vector<Segment> timeline; std::vector<Stats> processes; };

Result scheduleGuaranteed(const std::vector<Process> &processes)
{
    const std::size_t size = processes.size();
    std::vector<int> remaining(size), used(size, 0), starts(size, -1), completion(size, 0);
    for (std::size_t i = 0; i < size; ++i)
    {
        if (processes[i].arrival < 0 || processes[i].burst <= 0 || processes[i].weight <= 0)
            throw std::invalid_argument("invalid arrival, burst, or weight");
        remaining[i] = processes[i].burst;
    }
    Result result;
    int time = 0;
    std::size_t finished = 0;
    while (finished < size)
    {
        int selected = -1;
        for (std::size_t i = 0; i < size; ++i)
            if (remaining[i] > 0 && processes[i].arrival <= time &&
                (selected < 0 || static_cast<double>(used[i]) / processes[i].weight <
                 static_cast<double>(used[selected]) / processes[selected].weight))
                selected = static_cast<int>(i);
        if (selected < 0)
        {
            int next = 0x7fffffff;
            for (std::size_t i = 0; i < size; ++i)
                if (remaining[i] > 0 && processes[i].arrival < next) next = processes[i].arrival;
            result.timeline.push_back({-1, time, next});
            time = next;
            continue;
        }
        if (starts[selected] < 0) starts[selected] = time;
        result.timeline.push_back({processes[selected].id, time, time + 1});
        --remaining[selected];
        ++used[selected];
        ++time;
        if (remaining[selected] == 0)
        {
            completion[selected] = time;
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
    Result result = scheduleGuaranteed({{1, 0, 5, 1}, {2, 0, 5, 2}});
    for (const Segment &slice : result.timeline)
        std::cout << (slice.id < 0 ? "idle" : "P" + std::to_string(slice.id))
                  << "[" << slice.start << "," << slice.end << ") ";
    std::cout << '\n';
}
