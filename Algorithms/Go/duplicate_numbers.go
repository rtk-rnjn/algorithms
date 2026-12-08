package main

import "fmt"

func duplicateNumbers(values []int) []int {
	seen, added := make(map[int]bool), make(map[int]bool)
	result := []int{}
	for _, value := range values {
		if seen[value] && !added[value] {
			result = append(result, value)
			added[value] = true
		}
		seen[value] = true
	}
	return result
}

func main() { fmt.Println(duplicateNumbers([]int{1, 2, 3, 2, 4, 1})) }
