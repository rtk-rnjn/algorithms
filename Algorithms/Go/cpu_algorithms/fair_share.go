package main

import "fmt"

type FairShareProcess struct {
	ID, Arrival, Burst int
	User               string
	Share              float64
}

type FairShareSlice struct {
	ID, Start, End int
}

type FairShareStats struct {
	ID, Start, Completion, Waiting, Turnaround, Response int
}

func scheduleFairShare(processes []FairShareProcess) ([]FairShareSlice, []FairShareStats, error) {
	shares := make(map[string]float64)
	remaining, used, starts, completion := make([]int, len(processes)), make([]int, len(processes)), make([]int, len(processes)), make([]int, len(processes))
	for i, process := range processes {
		if process.Arrival < 0 || process.Burst <= 0 || process.Share <= 0 {
			return nil, nil, fmt.Errorf("invalid process %d arrival, burst, or share", process.ID)
		}
		if share, found := shares[process.User]; found && share != process.Share {
			return nil, nil, fmt.Errorf("user %s must have one consistent share", process.User)
		}
		shares[process.User], remaining[i], starts[i] = process.Share, process.Burst, -1
	}
	slices := make([]FairShareSlice, 0)
	time, finished := 0, 0
	for finished < len(processes) {
		selected := -1
		for i, process := range processes {
			if remaining[i] == 0 || process.Arrival > time {
				continue
			}
			if selected < 0 || userRatio(processes, used, process.User, shares) <
				userRatio(processes, used, processes[selected].User, shares) {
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
			slices = append(slices, FairShareSlice{ID: -1, Start: time, End: processes[next].Arrival})
			time = processes[next].Arrival
			continue
		}
		process := processes[selected]
		if starts[selected] < 0 {
			starts[selected] = time
		}
		slices = append(slices, FairShareSlice{ID: process.ID, Start: time, End: time + 1})
		remaining[selected]--
		used[selected]++
		time++
		if remaining[selected] == 0 {
			completion[selected] = time
			finished++
		}
	}
	stats := make([]FairShareStats, len(processes))
	for i, process := range processes {
		turnaround := completion[i] - process.Arrival
		stats[i] = FairShareStats{process.ID, starts[i], completion[i], turnaround - process.Burst, turnaround, starts[i] - process.Arrival}
	}
	return slices, stats, nil
}

func userRatio(processes []FairShareProcess, used []int, user string, shares map[string]float64) float64 {
	total := 0
	for i, process := range processes {
		if process.User == user {
			total += used[i]
		}
	}
	return float64(total) / shares[user]
}

func main() {
	slices, stats, err := scheduleFairShare([]FairShareProcess{{1, 0, 5, "alice", 1}, {2, 0, 5, "bob", 2}})
	if err != nil {
		panic(err)
	}
	fmt.Println(slices, stats)
}
