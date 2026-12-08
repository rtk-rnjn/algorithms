package main

import "fmt"

func bruteForce(text string, pattern string) int {
	if pattern == "" {
		return 0
	}
	for start := 0; start+len(pattern) <= len(text); start++ {
		if text[start:start+len(pattern)] == pattern {
			return start
		}
	}
	return -1
}

func main() { fmt.Println(bruteForce("ABABDABACDABABCABAB", "ABABCABAB")) }
