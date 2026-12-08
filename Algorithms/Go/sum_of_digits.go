package main

import "fmt"

func sumOfDigits(number int) int {
	if number < 0 {
		number = -number
	}
	total := 0
	for number > 0 {
		total += number % 10
		number /= 10
	}
	return total
}

func main() { fmt.Println(sumOfDigits(12345)) }
