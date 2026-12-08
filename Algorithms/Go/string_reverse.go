package main

import "fmt"

func stringReverse(value string) string {
	characters := []rune(value)
	for left, right := 0, len(characters)-1; left < right; left, right = left+1, right-1 {
		characters[left], characters[right] = characters[right], characters[left]
	}
	return string(characters)
}

func main() { fmt.Println(stringReverse("algorithm")) }
