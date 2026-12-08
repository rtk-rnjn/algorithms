package main

import "fmt"

func matrixMultiplication(left [][]int, right [][]int) ([][]int, error) {
	if len(left) == 0 || len(right) == 0 || len(left[0]) != len(right) {
		return nil, fmt.Errorf("incompatible matrix dimensions")
	}
	result := make([][]int, len(left))
	for row := range left {
		result[row] = make([]int, len(right[0]))
		for column := range right[0] {
			for inner := range right {
				result[row][column] += left[row][inner] * right[inner][column]
			}
		}
	}
	return result, nil
}

func main() {
	result, err := matrixMultiplication([][]int{{1, 2}, {3, 4}}, [][]int{{5, 6}, {7, 8}})
	fmt.Println(result, err)
}
