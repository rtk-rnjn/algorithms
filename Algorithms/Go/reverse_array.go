package main

import "fmt"

func reverseArray(values []int) []int {
	for left, right := 0, len(values)-1; left < right; left, right = left+1, right-1 {
		values[left], values[right] = values[right], values[left]
	}
	return values
}

func main() { fmt.Println(reverseArray([]int{1, 2, 3, 4, 5})) }
