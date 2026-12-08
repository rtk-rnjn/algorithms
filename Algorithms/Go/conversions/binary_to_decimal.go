package main

import (
	"fmt"
	"strconv"
)

func binaryToDecimal(value string) (int64, error) { return strconv.ParseInt(value, 2, 64) }

func main() { result, err := binaryToDecimal("10101"); fmt.Println(result, err) }
