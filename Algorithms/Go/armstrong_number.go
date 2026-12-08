package main

import "fmt"

func isArmstrong(number int) bool {
	if number < 0 {
		return false
	}
	digits, value := 0, number
	for value > 0 {
		digits++
		value /= 10
	}
	if digits == 0 {
		digits = 1
	}
	sum, value := 0, number
	for value > 0 {
		digit := value % 10
		sum += integerPower(digit, digits)
		value /= 10
	}
	return sum == number
}

func integerPower(base int, exponent int) int {
	result := 1
	for i := 0; i < exponent; i++ {
		result *= base
	}
	return result
}

func main() { fmt.Println(isArmstrong(153)) }
