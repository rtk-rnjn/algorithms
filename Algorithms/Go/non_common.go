package main

import (
	"fmt"
	"sort"
)

func nonCommon(first []int, second []int) []int {
	left, right := append([]int{}, first...), append([]int{}, second...)
	sort.Ints(left)
	sort.Ints(right)
	result := []int{}
	i, j := 0, 0
	for i < len(left) && j < len(right) {
		if left[i] < right[j] {
			result = append(result, left[i])
			i++
		} else if left[i] > right[j] {
			result = append(result, right[j])
			j++
		} else {
			i++
			j++
		}
	}
	result = append(result, left[i:]...)
	return append(result, right[j:]...)
}

func main() { fmt.Println(nonCommon([]int{1, 2, 3, 4}, []int{2, 4, 6})) }
