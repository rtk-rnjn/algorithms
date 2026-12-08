package main

import "fmt"

func moveByDPosition(values []int, distance int) []int {
	if len(values) == 0 {
		return values
	}
	distance %= len(values)
	if distance < 0 {
		distance += len(values)
	}
	return append(append([]int{}, values[distance:]...), values[:distance]...)
}

func main() { fmt.Println(moveByDPosition([]int{1, 2, 3, 4, 5}, 2)) }
