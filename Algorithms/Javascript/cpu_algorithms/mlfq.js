function schedule (processes) {
    const jobs = processes.map((process, index) => ({ ...process, index }));
    if (jobs.some((job) => job.arrival < 0 || job.burst <= 0)) {
        throw new RangeError('arrival must be non-negative and burst must be positive');
    }
    const quanta = [2, 4, 8];
    const remaining = jobs.map((job) => job.burst);
    const level = Array(jobs.length).fill(0);
    const usedAtLevel = Array(jobs.length).fill(0);
    const readySince = jobs.map((job) => job.arrival);
    const starts = Array(jobs.length).fill(null);
    const completion = Array(jobs.length).fill(0);
    const timeline = [];
    let time = 0;
    let finished = 0;
    while (finished < jobs.length) {
        if (time > 0 && time % 20 === 0) {
            jobs.forEach((_, index) => {
                if (remaining[index] > 0) {
                    level[index] = 0;
                    usedAtLevel[index] = 0;
                }
            });
        }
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
            level[first] - level[second] || readySince[first] - readySince[second] || first - second)[0];
        if (starts[index] === null) starts[index] = time;
        timeline.push({ id: jobs[index].id, start: time, end: time + 1 });
        remaining[index]--;
        usedAtLevel[index]++;
        time++;
        readySince[index] = time;
        if (remaining[index] === 0) {
            completion[index] = time;
            finished++;
        } else if (usedAtLevel[index] === quanta[level[index]]) {
            level[index] = Math.min(level[index] + 1, quanta.length - 1);
            usedAtLevel[index] = 0;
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
        { id: 1, arrival: 0, burst: 12 },
        { id: 2, arrival: 1, burst: 5 },
        { id: 3, arrival: 2, burst: 3 }
    ]));
}
module.exports = schedule;
