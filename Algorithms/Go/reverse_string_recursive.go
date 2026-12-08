package main

import "fmt"

func reverseStringRecursive(value string) string {
	characters := []rune(value)
	if len(characters) < 2 {
		return value
	}
	return string(characters[len(characters)-1]) + reverseStringRecursive(string(characters[:len(characters)-1]))
}

func main() { fmt.Println(reverseStringRecursive("algorithm")) }
