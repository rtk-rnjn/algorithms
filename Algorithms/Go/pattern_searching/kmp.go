package main

import "fmt"

func kmp(text string, pattern string) int {
	if pattern == "" {
		return 0
	}
	prefix := make([]int, len(pattern))
	for i, matched := 1, 0; i < len(pattern); {
		if pattern[i] == pattern[matched] {
			matched++
			prefix[i] = matched
			i++
		} else if matched > 0 {
			matched = prefix[matched-1]
		} else {
			i++
		}
	}
	for i, matched := 0, 0; i < len(text); {
		if text[i] == pattern[matched] {
			i++
			matched++
			if matched == len(pattern) {
				return i - matched
			}
		} else if matched > 0 {
			matched = prefix[matched-1]
		} else {
			i++
		}
	}
	return -1
}

func main() { fmt.Println(kmp("ABABDABACDABABCABAB", "ABABCABAB")) }
