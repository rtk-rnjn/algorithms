package main

import "fmt"

func smallestElementRecursive(values []int) (int, bool) {
	if len(values) == 0 {
		return 0, false
	}
	return smallestFrom(values, 1, values[0]), true
}
func smallestFrom(values []int, index int, smallest int) int {
	if index == len(values) {
		return smallest
	}
	if values[index] < smallest {
		smallest = values[index]
	}
	return smallestFrom(values, index+1, smallest)
}

func main() { fmt.Println(smallestElementRecursive([]int{5, 2, 8, 1, 4})) }
