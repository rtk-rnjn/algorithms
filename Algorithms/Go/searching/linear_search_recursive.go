package main

import "fmt"

func linearSearchRecursive(arr []int, target int) int { return searchFrom(arr, target, 0) }

func searchFrom(arr []int, target int, index int) int {
	if index == len(arr) {
		return -1
	}
	if arr[index] == target {
		return index
	}
	return searchFrom(arr, target, index+1)
}

func main() { fmt.Println(linearSearchRecursive([]int{2, 4, 6, 8}, 6)) }
