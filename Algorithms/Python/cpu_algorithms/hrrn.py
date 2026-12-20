from dataclasses import dataclass


@dataclass(frozen=True)
class Process:
    process_id: int
    arrival: int
    burst: int


def schedule(processes: list[Process]) -> tuple[list[tuple[int | None, int, int]], dict[int, dict[str, int]]]:
    if any(process.arrival < 0 or process.burst <= 0 for process in processes):
        raise ValueError("arrival must be non-negative and burst must be positive")
    remaining = set(range(len(processes)))
    timeline: list[tuple[int | None, int, int]] = []
    stats: dict[int, dict[str, int]] = {}
    time = 0
    while remaining:
        ready = [index for index in remaining if processes[index].arrival <= time]
        if not ready:
            next_time = min(processes[index].arrival for index in remaining)
            timeline.append((None, time, next_time))
            time = next_time
            continue
        index = max(
            ready,
            key=lambda i: (
                (time - processes[i].arrival + processes[i].burst) / processes[i].burst,
                -processes[i].arrival,
                -i,
            ),
        )
        process = processes[index]
        start = time
        time += process.burst
        timeline.append((process.process_id, start, time))
        turnaround = time - process.arrival
        stats[process.process_id] = {
            "start": start,
            "completion": time,
            "waiting": turnaround - process.burst,
            "turnaround": turnaround,
            "response": start - process.arrival,
        }
        remaining.remove(index)
    return timeline, stats


if __name__ == "__main__":
    jobs = [Process(1, 0, 7), Process(2, 2, 4), Process(3, 4, 1)]
    print(schedule(jobs))
