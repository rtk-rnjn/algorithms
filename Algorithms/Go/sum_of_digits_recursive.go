package main

import "fmt"

func sumOfDigitsRecursive(number int) int {
	if number < 0 {
		number = -number
	}
	if number < 10 {
		return number
	}
	return number%10 + sumOfDigitsRecursive(number/10)
}

func main() { fmt.Println(sumOfDigitsRecursive(12345)) }
