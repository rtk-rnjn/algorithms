package main

import "fmt"

type MLFQProcess struct {
	ID, Arrival, Burst int
}

type MLFQSlice struct {
	ID, Start, End int
}

type MLFQStats struct {
	ID, Start, Completion, Waiting, Turnaround, Response int
}

func scheduleMLFQ(processes []MLFQProcess) ([]MLFQSlice, []MLFQStats, error) {
	quanta := []int{2, 4, 8}
	remaining, level, used, readySince := make([]int, len(processes)), make([]int, len(processes)), make([]int, len(processes)), make([]int, len(processes))
	starts, completion := make([]int, len(processes)), make([]int, len(processes))
	for i, process := range processes {
		if process.Arrival < 0 || process.Burst <= 0 {
			return nil, nil, fmt.Errorf("invalid arrival or burst for process %d", process.ID)
		}
		remaining[i], readySince[i], starts[i] = process.Burst, process.Arrival, -1
	}
	slices := make([]MLFQSlice, 0)
	time, finished := 0, 0
	for finished < len(processes) {
		if time > 0 && time%20 == 0 {
			for i := range processes {
				if remaining[i] > 0 {
					level[i], used[i] = 0, 0
				}
			}
		}
		selected := -1
		for i, process := range processes {
			if remaining[i] == 0 || process.Arrival > time {
				continue
			}
			if selected < 0 || level[i] < level[selected] ||
				(level[i] == level[selected] && readySince[i] < readySince[selected]) {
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
			slices = append(slices, MLFQSlice{ID: -1, Start: time, End: processes[next].Arrival})
			time = processes[next].Arrival
			continue
		}
		process := processes[selected]
		if starts[selected] < 0 {
			starts[selected] = time
		}
		slices = append(slices, MLFQSlice{ID: process.ID, Start: time, End: time + 1})
		remaining[selected]--
		used[selected]++
		time++
		readySince[selected] = time
		if remaining[selected] == 0 {
			completion[selected] = time
			finished++
		} else if used[selected] == quanta[level[selected]] {
			if level[selected] < len(quanta)-1 {
				level[selected]++
			}
			used[selected] = 0
		}
	}
	stats := make([]MLFQStats, len(processes))
	for i, process := range processes {
		turnaround := completion[i] - process.Arrival
		stats[i] = MLFQStats{process.ID, starts[i], completion[i], turnaround - process.Burst, turnaround, starts[i] - process.Arrival}
	}
	return slices, stats, nil
}

func main() {
	slices, stats, err := scheduleMLFQ([]MLFQProcess{{1, 0, 12}, {2, 1, 5}, {3, 2, 3}})
	if err != nil {
		panic(err)
	}
	fmt.Println(slices, stats)
}
