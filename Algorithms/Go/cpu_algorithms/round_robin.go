package main

import "fmt"

type RRProcess struct {
	ID, Arrival, Burst int
}

type RRSlice struct {
	ID, Start, End int
}

type RRStats struct {
	ID, Start, Completion, Waiting, Turnaround, Response int
}

func scheduleRoundRobin(processes []RRProcess, quantum int) ([]RRSlice, []RRStats, error) {
	if quantum <= 0 {
		return nil, nil, fmt.Errorf("quantum must be positive")
	}
	order := make([]int, len(processes))
	remaining, starts, completion := make([]int, len(processes)), make([]int, len(processes)), make([]int, len(processes))
	for i := range processes {
		if processes[i].Arrival < 0 || processes[i].Burst <= 0 {
			return nil, nil, fmt.Errorf("invalid arrival or burst for process %d", processes[i].ID)
		}
		order[i], remaining[i], starts[i] = i, processes[i].Burst, -1
	}
	for i := 0; i < len(order); i++ {
		for j := i + 1; j < len(order); j++ {
			if processes[order[j]].Arrival < processes[order[i]].Arrival {
				order[i], order[j] = order[j], order[i]
			}
		}
	}
	queue := make([]int, 0, len(processes))
	slices := make([]RRSlice, 0)
	time, next, finished := 0, 0, 0
	for finished < len(processes) {
		if len(queue) == 0 && next < len(order) && time < processes[order[next]].Arrival {
			slices = append(slices, RRSlice{ID: -1, Start: time, End: processes[order[next]].Arrival})
			time = processes[order[next]].Arrival
		}
		for next < len(order) && processes[order[next]].Arrival <= time {
			queue = append(queue, order[next])
			next++
		}
		index := queue[0]
		queue = queue[1:]
		if starts[index] < 0 {
			starts[index] = time
		}
		duration := quantum
		if remaining[index] < duration {
			duration = remaining[index]
		}
		slices = append(slices, RRSlice{ID: processes[index].ID, Start: time, End: time + duration})
		time += duration
		remaining[index] -= duration
		for next < len(order) && processes[order[next]].Arrival <= time {
			queue = append(queue, order[next])
			next++
		}
		if remaining[index] > 0 {
			queue = append(queue, index)
		} else {
			completion[index] = time
			finished++
		}
	}
	stats := make([]RRStats, len(processes))
	for i, process := range processes {
		turnaround := completion[i] - process.Arrival
		stats[i] = RRStats{process.ID, starts[i], completion[i], turnaround - process.Burst, turnaround, starts[i] - process.Arrival}
	}
	return slices, stats, nil
}

func main() {
	slices, stats, err := scheduleRoundRobin([]RRProcess{{1, 0, 5}, {2, 1, 3}, {3, 2, 1}}, 2)
	if err != nil {
		panic(err)
	}
	fmt.Println(slices, stats)
}
