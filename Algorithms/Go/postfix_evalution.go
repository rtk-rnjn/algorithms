package main

import (
	"fmt"
	"strconv"
	"strings"
)

func evaluatePostfix(expression string) (int, error) {
	stack := []int{}
	for _, token := range strings.Fields(expression) {
		if len(token) == 1 && strings.ContainsRune("+-*/", rune(token[0])) {
			if len(stack) < 2 {
				return 0, fmt.Errorf("not enough operands")
			}
			right := stack[len(stack)-1]
			left := stack[len(stack)-2]
			stack = stack[:len(stack)-2]
			var value int
			switch token {
			case "+":
				value = left + right
			case "-":
				value = left - right
			case "*":
				value = left * right
			case "/":
				if right == 0 {
					return 0, fmt.Errorf("division by zero")
				}
				value = left / right
			}
			stack = append(stack, value)
		} else {
			value, err := strconv.Atoi(token)
			if err != nil {
				return 0, err
			}
			stack = append(stack, value)
		}
	}
	if len(stack) != 1 {
		return 0, fmt.Errorf("invalid postfix expression")
	}
	return stack[0], nil
}

func main() { value, err := evaluatePostfix("12 3 4 * +"); fmt.Println(value, err) }
