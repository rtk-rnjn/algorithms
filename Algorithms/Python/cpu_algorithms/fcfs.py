from __future__ import annotations

from dataclasses import dataclass


@dataclass
class Process:
    process_id: int
    arrival_time: int
    burst_time: int
    start_time: int = 0
    end_time: int = 0
    waiting_time: int = 0
    turnaround_time: int = 0


def schedule_fcfs(processes: list[Process]) -> list[Process]:
    current_time = 0
    for process in sorted(processes, key=lambda item: (item.arrival_time, item.process_id)):
        process.start_time = max(current_time, process.arrival_time)
        process.end_time = process.start_time + process.burst_time
        process.waiting_time = process.start_time - process.arrival_time
        process.turnaround_time = process.end_time - process.arrival_time
        current_time = process.end_time
    return processes


if __name__ == "__main__":
    jobs = [Process(1, 0, 4), Process(2, 1, 3), Process(3, 2, 1)]
    for job in schedule_fcfs(jobs):
        print(job)
