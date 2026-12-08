package main

import "fmt"

func countingSort(arr []int) []int {
	if len(arr) == 0 {
		return arr
	}
	minimum, maximum := arr[0], arr[0]
	for _, value := range arr[1:] {
		if value < minimum {
			minimum = value
		}
		if value > maximum {
			maximum = value
		}
	}
	counts := make([]int, maximum-minimum+1)
	for _, value := range arr {
		counts[value-minimum]++
	}
	index := 0
	for offset, count := range counts {
		for count > 0 {
			arr[index] = offset + minimum
			index++
			count--
		}
	}
	return arr
}

func main() { fmt.Println(countingSort([]int{4, -2, 2, 8, 3, 3, -1})) }
