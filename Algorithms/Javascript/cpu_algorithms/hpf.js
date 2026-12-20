function schedule (processes) {
    const jobs = processes.map((process, index) => ({ ...process, index, priority: process.priority ?? 0 }));
    if (jobs.some((job) => job.arrival < 0 || job.burst <= 0)) {
        throw new RangeError('arrival must be non-negative and burst must be positive');
    }
    const remaining = new Set(jobs.map((_, index) => index));
    const timeline = [];
    const stats = {};
    let time = 0;
    while (remaining.size) {
        const ready = [...remaining].filter((index) => jobs[index].arrival <= time);
        if (!ready.length) {
            const nextTime = Math.min(...[...remaining].map((index) => jobs[index].arrival));
            timeline.push({ id: null, start: time, end: nextTime });
            time = nextTime;
            continue;
        }
        const index = ready.sort((first, second) =>
            jobs[first].priority - jobs[second].priority
            || jobs[first].arrival - jobs[second].arrival
            || first - second)[0];
        const job = jobs[index];
        const start = time;
        time += job.burst;
        timeline.push({ id: job.id, start, end: time });
        const turnaround = time - job.arrival;
        stats[job.id] = {
            start,
            completion: time,
            waiting: turnaround - job.burst,
            turnaround,
            response: start - job.arrival
        };
        remaining.delete(index);
    }
    return { timeline, processes: stats };
}

if (require.main === module) {
    console.log(schedule([{ id: 1, arrival: 0, burst: 7, priority: 2 }, { id: 2, arrival: 2, burst: 4, priority: 1 }]));
}
module.exports = schedule;
