package main

import "fmt"

func secondLargest(values []int) (int, bool) {
	var largest, second int
	haveLargest, haveSecond := false, false
	for _, value := range values {
		if !haveLargest || value > largest {
			if !haveLargest || value != largest {
				second, haveSecond = largest, haveLargest
			}
			largest, haveLargest = value, true
		} else if value != largest && (!haveSecond || value > second) {
			second, haveSecond = value, true
		}
	}
	return second, haveSecond
}

func main() { fmt.Println(secondLargest([]int{4, 5, 6, 7, 45, 8, 9, 8})) }
