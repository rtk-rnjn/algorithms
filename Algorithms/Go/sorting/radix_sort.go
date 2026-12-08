package main

import "fmt"

func radixSort(arr []int) []int {
	negative, nonnegative := make([]int, 0), make([]int, 0)
	for _, value := range arr {
		if value < 0 {
			negative = append(negative, -value)
		} else {
			nonnegative = append(nonnegative, value)
		}
	}
	radixNonnegative(negative)
	radixNonnegative(nonnegative)
	result := make([]int, 0, len(arr))
	for i := len(negative) - 1; i >= 0; i-- {
		result = append(result, -negative[i])
	}
	return append(result, nonnegative...)
}

func radixNonnegative(arr []int) {
	maximum := 0
	for _, value := range arr {
		if value > maximum {
			maximum = value
		}
	}
	for place := 1; maximum/place > 0; place *= 10 {
		counts := make([]int, 10)
		output := make([]int, len(arr))
		for _, value := range arr {
			counts[value/place%10]++
		}
		for i := 1; i < len(counts); i++ {
			counts[i] += counts[i-1]
		}
		for i := len(arr) - 1; i >= 0; i-- {
			digit := arr[i] / place % 10
			counts[digit]--
			output[counts[digit]] = arr[i]
		}
		copy(arr, output)
		if place > maximum/10 {
			break
		}
	}
}

func main() { fmt.Println(radixSort([]int{170, -45, 75, -90, 802, 24, 2, 66})) }
