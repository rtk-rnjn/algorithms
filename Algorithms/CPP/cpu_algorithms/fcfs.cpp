#include <algorithm>
#include <iostream>
#include <vector>

struct Process
{
    int id;
    int arrival;
    int burst;
    int start;
    int end;
    int waiting;
    int turnaround;
};

std::vector<Process> fcfs(std::vector<Process> processes)
{
    std::stable_sort(processes.begin(), processes.end(), [](const Process &left, const Process &right) {
        return left.arrival < right.arrival;
    });
    int current = 0;
    for (Process &process : processes)
    {
        process.start = std::max(current, process.arrival);
        process.end = process.start + process.burst;
        process.waiting = process.start - process.arrival;
        process.turnaround = process.end - process.arrival;
        current = process.end;
    }
    return processes;
}

int main()
{
    const auto processes = fcfs({{1, 0, 4, 0, 0, 0, 0}, {2, 1, 3, 0, 0, 0, 0}});
    for (const Process &process : processes) std::cout << process.id << ": " << process.waiting << std::endl;
}
