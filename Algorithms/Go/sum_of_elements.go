package main

import "fmt"

func sumOfElements(values []int) int {
	total := 0
	for _, value := range values {
		total += value
	}
	return total
}

func main() { fmt.Println(sumOfElements([]int{2, 13, 14, 3, 5})) }
