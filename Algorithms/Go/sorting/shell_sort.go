package main

import "fmt"

func shellSort(arr []int) []int {
	for gap := len(arr) / 2; gap > 0; gap /= 2 {
		for i := gap; i < len(arr); i++ {
			value, j := arr[i], i
			for ; j >= gap && arr[j-gap] > value; j -= gap {
				arr[j] = arr[j-gap]
			}
			arr[j] = value
		}
	}
	return arr
}

func main() { fmt.Println(shellSort([]int{12, 34, 54, 2, 3})) }
