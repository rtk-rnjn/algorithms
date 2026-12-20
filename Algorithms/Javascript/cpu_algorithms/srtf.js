function schedule (processes) {
    const jobs = processes.map((process, index) => ({ ...process, index }));
    if (jobs.some((job) => job.arrival < 0 || job.burst <= 0)) {
        throw new RangeError('arrival must be non-negative and burst must be positive');
    }
    const remaining = jobs.map((job) => job.burst);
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
            remaining[first] - remaining[second]
            || jobs[first].arrival - jobs[second].arrival
            || first - second)[0];
        const job = jobs[index];
        if (starts[index] === null) starts[index] = time;
        const previous = timeline[timeline.length - 1];
        if (previous && previous.id === job.id && previous.end === time) previous.end++;
        else timeline.push({ id: job.id, start: time, end: time + 1 });
        remaining[index]--;
        time++;
        if (remaining[index] === 0) {
            completion[index] = time;
            finished++;
        }
    }
    const stats = {};
    jobs.forEach((job, index) => {
        stats[job.id] = {
            start: starts[index],
            completion: completion[index],
            waiting: completion[index] - job.arrival - job.burst,
            turnaround: completion[index] - job.arrival,
            response: starts[index] - job.arrival
        };
    });
    return { timeline, processes: stats };
}

if (require.main === module) {
    console.log(schedule([{ id: 1, arrival: 0, burst: 7 }, { id: 2, arrival: 2, burst: 4 }]));
}
module.exports = schedule;
