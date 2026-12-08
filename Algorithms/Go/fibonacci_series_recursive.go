package main

import "fmt"

func fibonacciRecursive(count int) []int {
	values := make([]int, count)
	fillFibonacci(values, 0, 0, 1)
	return values
}
func fillFibonacci(values []int, index int, first int, second int) {
	if index == len(values) {
		return
	}
	values[index] = first
	fillFibonacci(values, index+1, second, first+second)
}

func main() { fmt.Println(fibonacciRecursive(10)) }
