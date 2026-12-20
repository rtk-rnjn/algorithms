from collections import deque
from dataclasses import dataclass


@dataclass(frozen=True)
class Process:
    process_id: int
    arrival: int
    burst: int


def schedule(
    processes: list[Process],
    quantum: int,
) -> tuple[list[tuple[int | None, int, int]], dict[int, dict[str, int]]]:
    if quantum <= 0 or any(process.arrival < 0 or process.burst <= 0 for process in processes):
        raise ValueError("quantum must be positive; arrivals non-negative; bursts positive")
    order = sorted(range(len(processes)), key=lambda i: (processes[i].arrival, i))
    remaining = [process.burst for process in processes]
    starts: list[int | None] = [None] * len(processes)
    completion = [0] * len(processes)
    timeline: list[tuple[int | None, int, int]] = []
    ready: deque[int] = deque()
    next_process = 0
    time = 0

    while next_process < len(order) or ready:
        if not ready and next_process < len(order) and time < processes[order[next_process]].arrival:
            next_time = processes[order[next_process]].arrival
            timeline.append((None, time, next_time))
            time = next_time
        while next_process < len(order) and processes[order[next_process]].arrival <= time:
            ready.append(order[next_process])
            next_process += 1
        index = ready.popleft()
        process = processes[index]
        if starts[index] is None:
            starts[index] = time
        duration = min(quantum, remaining[index])
        timeline.append((process.process_id, time, time + duration))
        time += duration
        remaining[index] -= duration
        while next_process < len(order) and processes[order[next_process]].arrival <= time:
            ready.append(order[next_process])
            next_process += 1
        if remaining[index]:
            ready.append(index)
        else:
            completion[index] = time

    stats = {
        process.process_id: {
            "start": starts[index] if starts[index] is not None else process.arrival,
            "completion": completion[index],
            "waiting": completion[index] - process.arrival - process.burst,
            "turnaround": completion[index] - process.arrival,
            "response": (starts[index] if starts[index] is not None else process.arrival) - process.arrival,
        }
        for index, process in enumerate(processes)
    }
    return timeline, stats


if __name__ == "__main__":
    jobs = [Process(1, 0, 5), Process(2, 1, 3), Process(3, 2, 1)]
    print(schedule(jobs, 2))
