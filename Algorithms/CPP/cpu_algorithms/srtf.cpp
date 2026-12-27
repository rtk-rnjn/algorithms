#include <iostream>
#include <stdexcept>
#include <vector>

struct Process { int id; int arrival; int burst; };
struct Segment { int id; int start; int end; };
struct Stats { int id; int start; int completion; int waiting; int turnaround; int response; };
struct Result { std::vector<Segment> timeline; std::vector<Stats> processes; };

Result scheduleSRTF(const std::vector<Process> &processes)
{
    std::vector<int> remaining, starts(processes.size(), -1), completion(processes.size(), 0);
    for (const Process &process : processes)
    {
        if (process.arrival < 0 || process.burst <= 0) throw std::invalid_argument("invalid arrival or burst");
        remaining.push_back(process.burst);
    }
    Result result;
    int time = 0;
    std::size_t finished = 0;
    while (finished < processes.size())
    {
        int selected = -1;
        for (std::size_t i = 0; i < processes.size(); ++i)
            if (remaining[i] > 0 && processes[i].arrival <= time &&
                (selected < 0 || remaining[i] < remaining[selected]))
                selected = static_cast<int>(i);
        if (selected < 0)
        {
            int next = 0x7fffffff;
            for (std::size_t i = 0; i < processes.size(); ++i)
                if (remaining[i] > 0 && processes[i].arrival < next) next = processes[i].arrival;
            result.timeline.push_back({-1, time, next});
            time = next;
            continue;
        }
        if (starts[selected] < 0) starts[selected] = time;
        if (!result.timeline.empty() && result.timeline.back().id == processes[selected].id &&
            result.timeline.back().end == time)
            result.timeline.back().end++;
        else
            result.timeline.push_back({processes[selected].id, time, time + 1});
        --remaining[selected];
        ++time;
        if (remaining[selected] == 0)
        {
            completion[selected] = time;
            ++finished;
        }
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
    Result result = scheduleSRTF({{1, 0, 7}, {2, 2, 4}, {3, 4, 1}});
    for (const Segment &slice : result.timeline)
        std::cout << (slice.id < 0 ? "idle" : "P" + std::to_string(slice.id))
                  << "[" << slice.start << "," << slice.end << ") ";
    std::cout << '\n';
}
