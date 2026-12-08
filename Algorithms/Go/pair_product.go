package main

import "fmt"

type pair struct {
	first  int
	second int
}

func pairProduct(values []int, target int) []pair {
	result := []pair{}
	for i := 0; i < len(values); i++ {
		for j := i + 1; j < len(values); j++ {
			if values[i]*values[j] == target {
				result = append(result, pair{values[i], values[j]})
			}
		}
	}
	return result
}

func main() { fmt.Println(pairProduct([]int{1, 2, 3, 4, 5, 6}, 6)) }
