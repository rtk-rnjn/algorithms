package main

import "fmt"

func matrixMultiplicationRecursive(left [][]int, right [][]int) ([][]int, error) {
	if len(left) == 0 || len(right) == 0 || len(left[0]) != len(right) {
		return nil, fmt.Errorf("incompatible matrix dimensions")
	}
	result := make([][]int, len(left))
	for row := range left {
		result[row] = make([]int, len(right[0]))
		for column := range right[0] {
			result[row][column] = sumProducts(left[row], right, column, 0)
		}
	}
	return result, nil
}
func sumProducts(row []int, right [][]int, column int, index int) int {
	if index == len(row) {
		return 0
	}
	return row[index]*right[index][column] + sumProducts(row, right, column, index+1)
}

func main() {
	result, err := matrixMultiplicationRecursive([][]int{{1, 2}, {3, 4}}, [][]int{{5, 6}, {7, 8}})
	fmt.Println(result, err)
}
