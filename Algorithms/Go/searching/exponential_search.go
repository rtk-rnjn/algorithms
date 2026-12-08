package main

import "fmt"

func exponentialSearch(arr []int, target int) int {
	if len(arr) == 0 {
		return -1
	}
	if arr[0] == target {
		return 0
	}
	bound := 1
	for bound < len(arr) && arr[bound] < target {
		bound *= 2
	}
	left, right := bound/2, bound
	if right >= len(arr) {
		right = len(arr) - 1
	}
	for left <= right {
		middle := left + (right-left)/2
		if arr[middle] == target {
			return middle
		}
		if arr[middle] < target {
			left = middle + 1
		} else {
			right = middle - 1
		}
	}
	return -1
}

func main() { fmt.Println(exponentialSearch([]int{2, 3, 4, 10, 40}, 10)) }
