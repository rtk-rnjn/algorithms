package main

import "fmt"

type MLQProcess struct {
	ID, Arrival, Burst, Queue int
}

type MLQSlice struct {
	ID, Start, End int
}

type MLQStats struct {
	ID, Start, Completion, Waiting, Turnaround, Response int
}

func scheduleMLQ(processes []MLQProcess) ([]MLQSlice, []MLQStats, error) {
	remaining, readySince, starts, completion := make([]int, len(processes)), make([]int, len(processes)), make([]int, len(processes)), make([]int, len(processes))
	for i, process := range processes {
		if process.Arrival < 0 || process.Burst <= 0 || process.Queue < 0 {
			return nil, nil, fmt.Errorf("invalid process %d arrival, burst, or queue", process.ID)
		}
		remaining[i], readySince[i], starts[i] = process.Burst, process.Arrival, -1
	}
	slices := make([]MLQSlice, 0)
	time, finished := 0, 0
	for finished < len(processes) {
		selected := -1
		for i, process := range processes {
			if remaining[i] == 0 || process.Arrival > time {
				continue
			}
			if selected < 0 || process.Queue < processes[selected].Queue ||
				(process.Queue == processes[selected].Queue && readySince[i] < readySince[selected]) {
				selected = i
			}
		}
		if selected < 0 {
			next := -1
			for i, process := range processes {
				if remaining[i] > 0 && (next < 0 || process.Arrival < processes[next].Arrival) {
					next = i
				}
			}
			slices = append(slices, MLQSlice{ID: -1, Start: time, End: processes[next].Arrival})
			time = processes[next].Arrival
			continue
		}
		process := processes[selected]
		if starts[selected] < 0 {
			starts[selected] = time
		}
		slices = append(slices, MLQSlice{ID: process.ID, Start: time, End: time + 1})
		remaining[selected]--
		time++
		readySince[selected] = time
		if remaining[selected] == 0 {
			completion[selected] = time
			finished++
		}
	}
	stats := make([]MLQStats, len(processes))
	for i, process := range processes {
		turnaround := completion[i] - process.Arrival
		stats[i] = MLQStats{process.ID, starts[i], completion[i], turnaround - process.Burst, turnaround, starts[i] - process.Arrival}
	}
	return slices, stats, nil
}

func main() {
	slices, stats, err := scheduleMLQ([]MLQProcess{{1, 0, 5, 1}, {2, 0, 3, 0}, {3, 1, 2, 1}})
	if err != nil {
		panic(err)
	}
	fmt.Println(slices, stats)
}
