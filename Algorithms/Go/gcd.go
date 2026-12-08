package main

import "fmt"

func gcd(left int, right int) int {
	for right != 0 {
		left, right = right, left%right
	}
	if left < 0 {
		return -left
	}
	return left
}

func main() { fmt.Println(gcd(10, 15)) }
