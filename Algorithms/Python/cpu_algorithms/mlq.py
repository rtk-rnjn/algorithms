from dataclasses import dataclass


@dataclass(frozen=True)
class Process:
    process_id: int
    arrival: int
    burst: int
    queue: int


def schedule(processes: list[Process]) -> tuple[list[tuple[int | None, int, int]], dict[int, dict[str, int]]]:
    if any(process.arrival < 0 or process.burst <= 0 or process.queue < 0 for process in processes):
        raise ValueError("arrival and queue must be non-negative; burst must be positive")
    remaining = [process.burst for process in processes]
    ready_since = [process.arrival for process in processes]
    starts: list[int | None] = [None] * len(processes)
    completion = [0] * len(processes)
    timeline: list[tuple[int | None, int, int]] = []
    time = 0
    finished = 0
    while finished < len(processes):
        ready = [index for index, process in enumerate(processes) if remaining[index] and process.arrival <= time]
        if not ready:
            next_time = min(process.arrival for index, process in enumerate(processes) if remaining[index])
            timeline.append((None, time, next_time))
            time = next_time
            continue
        index = min(
            ready,
            key=lambda i: (processes[i].queue, ready_since[i], processes[i].arrival, i),
        )
        process = processes[index]
        if starts[index] is None:
            starts[index] = time
        timeline.append((process.process_id, time, time + 1))
        remaining[index] -= 1
        time += 1
        ready_since[index] = time
        if remaining[index] == 0:
            completion[index] = time
            finished += 1

    stats = {
        process.process_id: {
            "start": starts[i] if starts[i] is not None else process.arrival,
            "completion": completion[i],
            "waiting": completion[i] - process.arrival - process.burst,
            "turnaround": completion[i] - process.arrival,
            "response": (starts[i] if starts[i] is not None else process.arrival) - process.arrival,
        }
        for i, process in enumerate(processes)
    }
    return timeline, stats


if __name__ == "__main__":
    jobs = [Process(1, 0, 5, 1), Process(2, 0, 3, 0), Process(3, 1, 2, 1)]
    print(schedule(jobs))
