package main

import "fmt"

func oddEvenSort(arr []int) []int {
	sorted := false
	for !sorted {
		sorted = true
		for i := 1; i+1 < len(arr); i += 2 {
			if arr[i] > arr[i+1] {
				arr[i], arr[i+1] = arr[i+1], arr[i]
				sorted = false
			}
		}
		for i := 0; i+1 < len(arr); i += 2 {
			if arr[i] > arr[i+1] {
				arr[i], arr[i+1] = arr[i+1], arr[i]
				sorted = false
			}
		}
	}
	return arr
}

func main() { fmt.Println(oddEvenSort([]int{5, 3, 2, 4, 1})) }
