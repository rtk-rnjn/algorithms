package main

import "fmt"

type HRRNProcess struct {
	ID, Arrival, Burst int
}

type HRRNSlice struct {
	ID, Start, End int
}

type HRRNStats struct {
	ID, Start, Completion, Waiting, Turnaround, Response int
}

func scheduleHRRN(processes []HRRNProcess) ([]HRRNSlice, []HRRNStats, error) {
	remaining := make([]bool, len(processes))
	for i, process := range processes {
		if process.Arrival < 0 || process.Burst <= 0 {
			return nil, nil, fmt.Errorf("invalid arrival or burst for process %d", process.ID)
		}
		remaining[i] = true
	}
	slices := make([]HRRNSlice, 0)
	stats := make([]HRRNStats, len(processes))
	time, unfinished := 0, len(processes)
	for unfinished > 0 {
		selected := -1
		for i, process := range processes {
			if !remaining[i] || process.Arrival > time {
				continue
			}
			if selected < 0 {
				selected = i
				continue
			}
			ratio := float64(time-process.Arrival+process.Burst) / float64(process.Burst)
			best := processes[selected]
			bestRatio := float64(time-best.Arrival+best.Burst) / float64(best.Burst)
			if ratio > bestRatio || (ratio == bestRatio && process.Arrival < best.Arrival) {
				selected = i
			}
		}
		if selected < 0 {
			next := -1
			for i, process := range processes {
				if remaining[i] && (next < 0 || process.Arrival < processes[next].Arrival) {
					next = i
				}
			}
			slices = append(slices, HRRNSlice{ID: -1, Start: time, End: processes[next].Arrival})
			time = processes[next].Arrival
			continue
		}
		process := processes[selected]
		start := time
		time += process.Burst
		slices = append(slices, HRRNSlice{ID: process.ID, Start: start, End: time})
		turnaround := time - process.Arrival
		stats[selected] = HRRNStats{process.ID, start, time, turnaround - process.Burst, turnaround, start - process.Arrival}
		remaining[selected] = false
		unfinished--
	}
	return slices, stats, nil
}

func main() {
	slices, stats, err := scheduleHRRN([]HRRNProcess{{1, 0, 7}, {2, 2, 4}, {3, 4, 1}})
	if err != nil {
		panic(err)
	}
	fmt.Println(slices, stats)
}
