package main

import "fmt"

func rabinKarp(text string, pattern string) int {
	const base, modulus = 256, 101
	length := len(pattern)
	if length == 0 {
		return 0
	}
	if length > len(text) {
		return -1
	}
	power, patternHash, windowHash := 1, 0, 0
	for i := 0; i < length-1; i++ {
		power = power * base % modulus
	}
	for i := 0; i < length; i++ {
		patternHash = (base*patternHash + int(pattern[i])) % modulus
		windowHash = (base*windowHash + int(text[i])) % modulus
	}
	for start := 0; start+length <= len(text); start++ {
		if patternHash == windowHash && text[start:start+length] == pattern {
			return start
		}
		if start+length < len(text) {
			windowHash = (base*(windowHash-int(text[start])*power) + int(text[start+length])) % modulus
			if windowHash < 0 {
				windowHash += modulus
			}
		}
	}
	return -1
}

func main() { fmt.Println(rabinKarp("GEEKS FOR GEEKS", "FOR")) }
