package main

import "fmt"

func smallestElement(values []int) (int, bool) {
	if len(values) == 0 {
		return 0, false
	}
	smallest := values[0]
	for _, value := range values[1:] {
		if value < smallest {
			smallest = value
		}
	}
	return smallest, true
}

func main() { fmt.Println(smallestElement([]int{5, 2, 8, 1, 4})) }
