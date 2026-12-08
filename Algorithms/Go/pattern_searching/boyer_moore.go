package main

import "fmt"

func boyerMoore(text string, pattern string) int {
	if pattern == "" {
		return 0
	}
	last := make(map[byte]int)
	for i := 0; i < len(pattern); i++ {
		last[pattern[i]] = i
	}
	for start := 0; start+len(pattern) <= len(text); {
		index := len(pattern) - 1
		for index >= 0 && pattern[index] == text[start+index] {
			index--
		}
		if index < 0 {
			return start
		}
		shift, exists := last[text[start+index]]
		if !exists {
			shift = -1
		}
		start += maxInt(1, index-shift)
	}
	return -1
}

func maxInt(left int, right int) int {
	if left > right {
		return left
	}
	return right
}

func main() { fmt.Println(boyerMoore("HERE IS A SIMPLE EXAMPLE", "EXAMPLE")) }
