package main

import "fmt"

func factorialTailRecursive(number uint64, accumulator uint64) uint64 {
	if number < 2 {
		return accumulator
	}
	return factorialTailRecursive(number-1, accumulator*number)
}

func main() { fmt.Println(factorialTailRecursive(5, 1)) }
