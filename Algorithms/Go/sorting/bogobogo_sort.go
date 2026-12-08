package main

import (
	"fmt"
	"math/rand"
)

func bogoBogoSort(values []int) []int {
	for !isSorted(values) {
		rand.Shuffle(len(values), func(i int, j int) { values[i], values[j] = values[j], values[i] })
	}
	return values
}

func isSorted(values []int) bool {
	for i := 1; i < len(values); i++ {
		if values[i-1] > values[i] {
			return false
		}
	}
	return true
}

func main() { fmt.Println(bogoBogoSort([]int{2, 1})) }
