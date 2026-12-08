package main

import "fmt"

func interpolationSearch(arr []int, target int) int {
	low, high := 0, len(arr)-1
	for low <= high && target >= arr[low] && target <= arr[high] {
		if arr[low] == arr[high] {
			if arr[low] == target {
				return low
			}
			return -1
		}
		position := low + (target-arr[low])*(high-low)/(arr[high]-arr[low])
		if arr[position] == target {
			return position
		}
		if arr[position] < target {
			low = position + 1
		} else {
			high = position - 1
		}
	}
	return -1
}

func main() { fmt.Println(interpolationSearch([]int{10, 20, 30, 40, 50}, 40)) }
