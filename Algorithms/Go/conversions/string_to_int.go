package main

import (
	"fmt"
	"strconv"
)

func stringToInt(value string) (int, error) { return strconv.Atoi(value) }

func main() { result, err := stringToInt("2026"); fmt.Println(result, err) }
