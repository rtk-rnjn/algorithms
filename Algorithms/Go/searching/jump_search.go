package main

import "fmt"

func jumpSearch(arr []int, target int) int {
	step := 1
	for step*step < len(arr) {
		step++
	}
	start, end := 0, step
	for start < len(arr) && arr[minInt(end, len(arr))-1] < target {
		start = end
		end += step
		if start >= len(arr) {
			return -1
		}
	}
	for i := start; i < minInt(end, len(arr)); i++ {
		if arr[i] == target {
			return i
		}
	}
	return -1
}

func minInt(left int, right int) int {
	if left < right {
		return left
	}
	return right
}

func main() { fmt.Println(jumpSearch([]int{1, 3, 5, 7, 9, 11}, 7)) }
