package main

import (
	"fmt"
	"sort"
)

type Process struct {
	ID         int
	Arrival    int
	Burst      int
	Start      int
	End        int
	Waiting    int
	Turnaround int
}

func scheduleFCFS(processes []Process) []Process {
	sort.SliceStable(processes, func(i int, j int) bool { return processes[i].Arrival < processes[j].Arrival })
	current := 0
	for i := range processes {
		process := &processes[i]
		if current < process.Arrival {
			current = process.Arrival
		}
		process.Start = current
		process.End = current + process.Burst
		process.Waiting = process.Start - process.Arrival
		process.Turnaround = process.End - process.Arrival
		current = process.End
	}
	return processes
}

func main() {
	fmt.Println(scheduleFCFS([]Process{{ID: 1, Arrival: 0, Burst: 4}, {ID: 2, Arrival: 1, Burst: 3}}))
}
