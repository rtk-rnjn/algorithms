function schedule (processes) {
    const jobs = processes.map((process, index) => ({ ...process, index, queue: process.queue ?? 0 }));
    if (jobs.some((job) => job.arrival < 0 || job.burst <= 0 || job.queue < 0)) {
        throw new RangeError('arrival and queue must be non-negative; burst must be positive');
    }
    const remaining = jobs.map((job) => job.burst);
    const readySince = jobs.map((job) => job.arrival);
    const starts = Array(jobs.length).fill(null);
    const completion = Array(jobs.length).fill(0);
    const timeline = [];
    let time = 0;
    let finished = 0;
    while (finished < jobs.length) {
        const ready = jobs.map((_, index) => index)
            .filter((index) => remaining[index] > 0 && jobs[index].arrival <= time);
        if (!ready.length) {
            const nextTime = Math.min(...jobs.map((job, index) =>
                remaining[index] > 0 ? job.arrival : Infinity));
            timeline.push({ id: null, start: time, end: nextTime });
            time = nextTime;
            continue;
        }
        const index = ready.sort((first, second) =>
            jobs[first].queue - jobs[second].queue
            || readySince[first] - readySince[second]
            || jobs[first].arrival - jobs[second].arrival
            || first - second)[0];
        if (starts[index] === null) starts[index] = time;
        timeline.push({ id: jobs[index].id, start: time, end: time + 1 });
        remaining[index]--;
        time++;
        readySince[index] = time;
        if (remaining[index] === 0) {
            completion[index] = time;
            finished++;
        }
    }
    const stats = {};
    jobs.forEach((job, index) => {
        const turnaround = completion[index] - job.arrival;
        stats[job.id] = {
            start: starts[index],
            completion: completion[index],
            waiting: turnaround - job.burst,
            turnaround,
            response: starts[index] - job.arrival
        };
    });
    return { timeline, processes: stats };
}

if (require.main === module) {
    console.log(schedule([
        { id: 1, arrival: 0, burst: 5, queue: 1 },
        { id: 2, arrival: 0, burst: 3, queue: 0 },
        { id: 3, arrival: 1, burst: 2, queue: 1 }
    ]));
}
module.exports = schedule;
