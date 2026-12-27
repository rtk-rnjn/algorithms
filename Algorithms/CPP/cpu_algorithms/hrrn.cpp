#include <iostream>
#include <stdexcept>
#include <vector>

struct Process { int id; int arrival; int burst; };
struct Segment { int id; int start; int end; };
struct Stats { int id; int start; int completion; int waiting; int turnaround; int response; };
struct Result { std::vector<Segment> timeline; std::vector<Stats> processes; };

Result scheduleHRRN(const std::vector<Process> &processes)
{
    std::vector<bool> done(processes.size(), false);
    std::vector<int> starts(processes.size(), -1), completion(processes.size(), 0);
    Result result;
    int time = 0;
    std::size_t finished = 0;
    for (const Process &process : processes)
        if (process.arrival < 0 || process.burst <= 0) throw std::invalid_argument("invalid arrival or burst");
    while (finished < processes.size())
    {
        int selected = -1;
        double best = -1;
        for (std::size_t i = 0; i < processes.size(); ++i)
            if (!done[i] && processes[i].arrival <= time)
            {
                double ratio = static_cast<double>(time - processes[i].arrival + processes[i].burst) /
                               processes[i].burst;
                if (ratio > best)
                {
                    selected = static_cast<int>(i);
                    best = ratio;
                }
            }
        if (selected < 0)
        {
            int next = 0x7fffffff;
            for (std::size_t i = 0; i < processes.size(); ++i)
                if (!done[i] && processes[i].arrival < next) next = processes[i].arrival;
            result.timeline.push_back({-1, time, next});
            time = next;
            continue;
        }
        const Process &process = processes[selected];
        starts[selected] = time;
        time += process.burst;
        completion[selected] = time;
        result.timeline.push_back({process.id, starts[selected], time});
        done[selected] = true;
        ++finished;
    }
    for (std::size_t i = 0; i < processes.size(); ++i)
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
    Result result = scheduleHRRN({{1, 0, 7}, {2, 2, 4}, {3, 4, 1}});
    for (const Segment &slice : result.timeline)
        std::cout << (slice.id < 0 ? "idle" : "P" + std::to_string(slice.id))
                  << "[" << slice.start << "," << slice.end << ") ";
    std::cout << '\n';
}
