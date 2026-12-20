package main

import "fmt"

type SRTFProcess struct {
	ID, Arrival, Burst int
}

type SRTFSlice struct {
	ID, Start, End int
}

type SRTFStats struct {
	ID, Start, Completion, Waiting, Turnaround, Response int
}

func scheduleSRTF(processes []SRTFProcess) ([]SRTFSlice, []SRTFStats, error) {
	remaining := make([]int, len(processes))
	starts := make([]int, len(processes))
	completion := make([]int, len(processes))
	for i, process := range processes {
		if process.Arrival < 0 || process.Burst <= 0 {
			return nil, nil, fmt.Errorf("invalid arrival or burst for process %d", process.ID)
		}
		remaining[i], starts[i] = process.Burst, -1
	}
	slices := make([]SRTFSlice, 0)
	time, finished := 0, 0
	for finished < len(processes) {
		selected := -1
		for i, process := range processes {
			if remaining[i] > 0 && process.Arrival <= time &&
				(selected < 0 || remaining[i] < remaining[selected] ||
					(remaining[i] == remaining[selected] && process.Arrival < processes[selected].Arrival)) {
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
			slices = append(slices, SRTFSlice{ID: -1, Start: time, End: processes[next].Arrival})
			time = processes[next].Arrival
			continue
		}
		process := processes[selected]
		if starts[selected] < 0 {
			starts[selected] = time
		}
		if len(slices) > 0 && slices[len(slices)-1].ID == process.ID && slices[len(slices)-1].End == time {
			slices[len(slices)-1].End++
		} else {
			slices = append(slices, SRTFSlice{ID: process.ID, Start: time, End: time + 1})
		}
		remaining[selected]--
		time++
		if remaining[selected] == 0 {
			completion[selected] = time
			finished++
		}
	}
	stats := make([]SRTFStats, len(processes))
	for i, process := range processes {
		turnaround := completion[i] - process.Arrival
		stats[i] = SRTFStats{process.ID, starts[i], completion[i], turnaround - process.Burst, turnaround, starts[i] - process.Arrival}
	}
	return slices, stats, nil
}

func main() {
	slices, stats, err := scheduleSRTF([]SRTFProcess{{1, 0, 7}, {2, 2, 4}, {3, 4, 1}})
	if err != nil {
		panic(err)
	}
	fmt.Println(slices, stats)
}
