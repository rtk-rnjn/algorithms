const scheduleFCFS = (processes) => {
    let currentTime = 0;
    return [...processes].sort((left, right) => left.arrival - right.arrival).map((process) => {
        const start = Math.max(currentTime, process.arrival);
        const end = start + process.burst;
        currentTime = end;
        return {
            ...process,
            start,
            end,
            waiting: start - process.arrival,
            turnaround: end - process.arrival
        };
    });
};

console.log(scheduleFCFS([{ id: 1, arrival: 0, burst: 4 }, { id: 2, arrival: 1, burst: 3 }]));
