package main

import "fmt"

func spiralTravel(matrix [][]int) []int {
	if len(matrix) == 0 || len(matrix[0]) == 0 {
		return []int{}
	}
	top, bottom, left, right := 0, len(matrix)-1, 0, len(matrix[0])-1
	result := make([]int, 0, len(matrix)*len(matrix[0]))
	for top <= bottom && left <= right {
		for column := left; column <= right; column++ {
			result = append(result, matrix[top][column])
		}
		top++
		for row := top; row <= bottom; row++ {
			result = append(result, matrix[row][right])
		}
		right--
		if top <= bottom {
			for column := right; column >= left; column-- {
				result = append(result, matrix[bottom][column])
			}
			bottom--
		}
		if left <= right {
			for row := bottom; row >= top; row-- {
				result = append(result, matrix[row][left])
			}
			left++
		}
	}
	return result
}

func main() { fmt.Println(spiralTravel([][]int{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}})) }
