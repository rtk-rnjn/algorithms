package main

import (
	"fmt"
	"math/rand"
)

func bozoSort(values []int) []int {
	for !isSorted(values) {
		left, right := rand.Intn(len(values)), rand.Intn(len(values))
		values[left], values[right] = values[right], values[left]
	}
	return values
}
func isSorted(values []int) bool {
	for i := 1; i < len(values); i++ {
		if values[i-1] > values[i] {
			return false
		}
	}
	return true
}

func main() { fmt.Println(bozoSort([]int{2, 1})) }
