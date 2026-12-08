package main

import "fmt"

func singleOccurrence(values []int) int {
	result := 0
	for _, value := range values {
		result ^= value
	}
	return result
}

func main() { fmt.Println(singleOccurrence([]int{1, 2, 3, 2, 1})) }
