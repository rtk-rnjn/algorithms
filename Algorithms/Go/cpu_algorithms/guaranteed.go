package main

import "fmt"

type GuaranteedProcess struct {
	ID, Arrival, Burst int
	Weight             float64
}

type GuaranteedSlice struct {
	ID, Start, End int
}

type GuaranteedStats struct {
	ID, Start, Completion, Waiting, Turnaround, Response int
}

func scheduleGuaranteed(processes []GuaranteedProcess) ([]GuaranteedSlice, []GuaranteedStats, error) {
	remaining, used, starts, completion := make([]int, len(processes)), make([]int, len(processes)), make([]int, len(processes)), make([]int, len(processes))
	for i, process := range processes {
		if process.Arrival < 0 || process.Burst <= 0 || process.Weight <= 0 {
			return nil, nil, fmt.Errorf("invalid process %d arrival, burst, or weight", process.ID)
		}
		remaining[i], starts[i] = process.Burst, -1
	}
	slices := make([]GuaranteedSlice, 0)
	time, finished := 0, 0
	for finished < len(processes) {
		selected := -1
		for i, process := range processes {
			if remaining[i] == 0 || process.Arrival > time {
				continue
			}
			if selected < 0 || float64(used[i])/process.Weight <
				float64(used[selected])/processes[selected].Weight {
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
			slices = append(slices, GuaranteedSlice{ID: -1, Start: time, End: processes[next].Arrival})
			time = processes[next].Arrival
			continue
		}
		process := processes[selected]
		if starts[selected] < 0 {
			starts[selected] = time
		}
		slices = append(slices, GuaranteedSlice{ID: process.ID, Start: time, End: time + 1})
		remaining[selected]--
		used[selected]++
		time++
		if remaining[selected] == 0 {
			completion[selected] = time
			finished++
		}
	}
	stats := make([]GuaranteedStats, len(processes))
	for i, process := range processes {
		turnaround := completion[i] - process.Arrival
		stats[i] = GuaranteedStats{process.ID, starts[i], completion[i], turnaround - process.Burst, turnaround, starts[i] - process.Arrival}
	}
	return slices, stats, nil
}

func main() {
	slices, stats, err := scheduleGuaranteed([]GuaranteedProcess{{1, 0, 5, 1}, {2, 0, 5, 2}})
	if err != nil {
		panic(err)
	}
	fmt.Println(slices, stats)
}
