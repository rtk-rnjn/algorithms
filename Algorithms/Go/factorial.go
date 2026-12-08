package main

import "fmt"

func factorial(number uint) uint64 {
	result := uint64(1)
	for value := uint(2); value <= number; value++ {
		result *= uint64(value)
	}
	return result
}

func main() { fmt.Println(factorial(5)) }
