package main

import "fmt"

func isPrime(number int) bool {
	if number < 2 {
		return false
	}
	for divisor := 2; divisor <= number/divisor; divisor++ {
		if number%divisor == 0 {
			return false
		}
	}
	return true
}

func main() { fmt.Println(isPrime(29)) }
