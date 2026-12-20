function schedule (processes, quantum) {
    if (!Number.isInteger(quantum) || quantum <= 0) throw new RangeError('quantum must be positive');
    const jobs = processes.map((process, index) => ({ ...process, index }));
    if (jobs.some((job) => job.arrival < 0 || job.burst <= 0)) {
        throw new RangeError('arrival must be non-negative and burst must be positive');
    }
    const order = jobs.map((_, index) => index)
        .sort((first, second) => jobs[first].arrival - jobs[second].arrival || first - second);
    const remaining = jobs.map((job) => job.burst);
    const starts = Array(jobs.length).fill(null);
    const completion = Array(jobs.length).fill(0);
    const timeline = [];
    const ready = [];
    let next = 0;
    let time = 0;
    while (next < order.length || ready.length) {
        if (!ready.length && next < order.length && time < jobs[order[next]].arrival) {
            const nextTime = jobs[order[next]].arrival;
            timeline.push({ id: null, start: time, end: nextTime });
            time = nextTime;
        }
        while (next < order.length && jobs[order[next]].arrival <= time) ready.push(order[next++]);
        const index = ready.shift();
        const job = jobs[index];
        if (starts[index] === null) starts[index] = time;
        const duration = Math.min(quantum, remaining[index]);
        timeline.push({ id: job.id, start: time, end: time + duration });
        time += duration;
        remaining[index] -= duration;
        while (next < order.length && jobs[order[next]].arrival <= time) ready.push(order[next++]);
        if (remaining[index]) ready.push(index);
        else completion[index] = time;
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
    console.log(schedule([{ id: 1, arrival: 0, burst: 5 }, { id: 2, arrival: 1, burst: 3 }], 2));
}
module.exports = schedule;
