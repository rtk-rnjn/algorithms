package main

import (
	"fmt"
	"strconv"
)

func intToString(value int) string { return strconv.Itoa(value) }

func main() { fmt.Println(intToString(2026)) }
