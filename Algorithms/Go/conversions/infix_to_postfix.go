package main

import (
	"fmt"
	"strings"
)

func infixToPostfix(expression string) (string, error) {
	precedence := map[string]int{"+": 1, "-": 1, "*": 2, "/": 2}
	operators := []string{}
	output := []string{}
	for _, token := range strings.Fields(expression) {
		if _, operator := precedence[token]; !operator && token != "(" && token != ")" {
			output = append(output, token)
			continue
		}
		if token == "(" {
			operators = append(operators, token)
			continue
		}
		if token == ")" {
			for len(operators) > 0 && operators[len(operators)-1] != "(" {
				output = append(output, operators[len(operators)-1])
				operators = operators[:len(operators)-1]
			}
			if len(operators) == 0 {
				return "", fmt.Errorf("unmatched closing parenthesis")
			}
			operators = operators[:len(operators)-1]
			continue
		}
		for len(operators) > 0 && operators[len(operators)-1] != "(" && precedence[operators[len(operators)-1]] >= precedence[token] {
			output = append(output, operators[len(operators)-1])
			operators = operators[:len(operators)-1]
		}
		operators = append(operators, token)
	}
	for len(operators) > 0 {
		top := operators[len(operators)-1]
		if top == "(" {
			return "", fmt.Errorf("unmatched opening parenthesis")
		}
		output = append(output, top)
		operators = operators[:len(operators)-1]
	}
	return strings.Join(output, " "), nil
}

func main() { result, err := infixToPostfix("3 + 4 * 2"); fmt.Println(result, err) }
