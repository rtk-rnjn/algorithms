package main

import "fmt"

func heapSort(arr []int) {
	for root := len(arr)/2 - 1; root >= 0; root-- {
		siftDown(arr, root, len(arr))
	}
	for end := len(arr) - 1; end > 0; end-- {
		arr[0], arr[end] = arr[end], arr[0]
		siftDown(arr, 0, end)
	}
}

func siftDown(arr []int, root int, end int) {
	for child := 2*root + 1; child < end; child = 2*root + 1 {
		if child+1 < end && arr[child] < arr[child+1] {
			child++
		}
		if arr[root] >= arr[child] {
			return
		}
		arr[root], arr[child] = arr[child], arr[root]
		root = child
	}
}

func main() { values := []int{4, 10, 3, 5, 1}; heapSort(values); fmt.Println(values) }
