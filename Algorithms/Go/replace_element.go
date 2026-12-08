package main

import "fmt"

func replaceElement(values []int, target int, replacement int) int {
	count := 0
	for index, value := range values {
		if value == target {
			values[index] = replacement
			count++
		}
	}
	return count
}

func main() { values := []int{1, 2, 3, 4, 3}; fmt.Println(replaceElement(values, 3, 7), values) }
