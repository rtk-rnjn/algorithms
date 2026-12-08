package main

import "fmt"

func largestElement(values []int) (int, bool) {
	if len(values) == 0 {
		return 0, false
	}
	largest := values[0]
	for _, value := range values[1:] {
		if value > largest {
			largest = value
		}
	}
	return largest, true
}

func main() { fmt.Println(largestElement([]int{-1, -11, 5, 6, 7, 9})) }
