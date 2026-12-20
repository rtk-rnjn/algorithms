from dataclasses import dataclass


@dataclass(frozen=True)
class Process:
    process_id: int
    arrival: int
    burst: int


def schedule(processes: list[Process]) -> tuple[list[tuple[int | None, int, int]], dict[int, dict[str, int]]]:
    if any(process.arrival < 0 or process.burst <= 0 for process in processes):
        raise ValueError("arrival must be non-negative and burst must be positive")
    remaining = [process.burst for process in processes]
    starts: list[int | None] = [None] * len(processes)
    completion = [0] * len(processes)
    timeline: list[tuple[int | None, int, int]] = []
    time = 0
    finished = 0
    while finished < len(processes):
        ready = [index for index, process in enumerate(processes) if remaining[index] > 0 and process.arrival <= time]
        if not ready:
            next_time = min(process.arrival for index, process in enumerate(processes) if remaining[index] > 0)
            timeline.append((None, time, next_time))
            time = next_time
            continue
        index = min(ready, key=lambda i: (remaining[i], processes[i].arrival, i))
        process = processes[index]
        if starts[index] is None:
            starts[index] = time
        if timeline and timeline[-1][0] == process.process_id and timeline[-1][2] == time:
            prior = timeline[-1]
            timeline[-1] = (process.process_id, prior[1], time + 1)
        else:
            timeline.append((process.process_id, time, time + 1))
        remaining[index] -= 1
        time += 1
        if remaining[index] == 0:
            completion[index] = time
            finished += 1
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
    jobs = [Process(1, 0, 7), Process(2, 2, 4), Process(3, 4, 1)]
    print(schedule(jobs))
