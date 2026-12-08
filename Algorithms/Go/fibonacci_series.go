package main

import "fmt"

func fibonacciSeries(count int) []int {
	values := make([]int, count)
	first, second := 0, 1
	for i := range values {
		values[i] = first
		first, second = second, first+second
	}
	return values
}

func main() { fmt.Println(fibonacciSeries(10)) }
