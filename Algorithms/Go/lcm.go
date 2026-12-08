package main

import "fmt"

func lcm(left int, right int) int {
	if left == 0 || right == 0 {
		return 0
	}
	return absInt(left / gcd(left, right) * right)
}
func absInt(value int) int {
	if value < 0 {
		return -value
	}
	return value
}

func main() { fmt.Println(lcm(12, 18)) }
