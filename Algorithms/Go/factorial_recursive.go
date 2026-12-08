package main

import "fmt"

func factorialRecursive(number uint) uint64 {
	if number < 2 {
		return 1
	}
	return uint64(number) * factorialRecursive(number-1)
}

func main() { fmt.Println(factorialRecursive(5)) }
