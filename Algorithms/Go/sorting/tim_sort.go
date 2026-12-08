package main

import "fmt"

const minRun = 32

func timSort(arr []int) []int {
	for start := 0; start < len(arr); start += minRun {
		end := start + minRun
		if end > len(arr) {
			end = len(arr)
		}
		insertionSortRange(arr, start, end)
	}
	for width := minRun; width < len(arr); width *= 2 {
		for left := 0; left < len(arr); left += 2 * width {
			middle, right := left+width, left+2*width
			if middle > len(arr) {
				middle = len(arr)
			}
			if right > len(arr) {
				right = len(arr)
			}
			if middle < right {
				mergeRuns(arr, left, middle, right)
			}
		}
	}
	return arr
}

func insertionSortRange(arr []int, start int, end int) {
	for i := start + 1; i < end; i++ {
		value, j := arr[i], i
		for j > start && arr[j-1] > value {
			arr[j] = arr[j-1]
			j--
		}
		arr[j] = value
	}
}

func mergeRuns(arr []int, left int, middle int, right int) {
	merged := make([]int, 0, right-left)
	i, j := left, middle
	for i < middle && j < right {
		if arr[i] <= arr[j] {
			merged = append(merged, arr[i])
			i++
		} else {
			merged = append(merged, arr[j])
			j++
		}
	}
	merged = append(merged, arr[i:middle]...)
	merged = append(merged, arr[j:right]...)
	copy(arr[left:right], merged)
}

func main() { fmt.Println(timSort([]int{5, 21, 7, 23, 19, 2, 1, 9})) }
