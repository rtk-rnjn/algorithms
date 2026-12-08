package main

import "fmt"

func printHeadRecursive(values []int, index int) {
	if index == len(values) {
		return
	}
	fmt.Println(values[index])
	printHeadRecursive(values, index+1)
}

func main() { printHeadRecursive([]int{4, 5, 6, 7, 8, 9}, 0) }
