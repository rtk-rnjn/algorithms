function schedule (processes) {
    const jobs = processes.map((process, index) => ({
        ...process,
        index,
        user: process.user ?? 'default',
        share: process.share ?? 1
    }));
    if (jobs.some((job) => job.arrival < 0 || job.burst <= 0 || job.share <= 0)) {
        throw new RangeError('arrival must be non-negative; burst and share must be positive');
    }
    const shares = new Map();
    jobs.forEach((job) => {
        if (shares.has(job.user) && shares.get(job.user) !== job.share) {
            throw new TypeError('processes belonging to one user must have the same share');
        }
        shares.set(job.user, job.share);
    });
    const remaining = jobs.map((job) => job.burst);
    const used = Array(jobs.length).fill(0);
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
        const usage = new Map();
        jobs.forEach((job, index) => usage.set(job.user, (usage.get(job.user) || 0) + used[index]));
        const index = ready.sort((first, second) =>
            usage.get(jobs[first].user) / jobs[first].share
                - usage.get(jobs[second].user) / jobs[second].share
            || jobs[first].arrival - jobs[second].arrival
            || first - second)[0];
        if (starts[index] === null) starts[index] = time;
        timeline.push({ id: jobs[index].id, start: time, end: time + 1 });
        remaining[index]--;
        used[index]++;
        time++;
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
        { id: 1, arrival: 0, burst: 5, user: 'alice' },
        { id: 2, arrival: 0, burst: 5, user: 'bob', share: 2 }
    ]));
}
module.exports = schedule;
