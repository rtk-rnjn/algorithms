package main

import "fmt"

func fahrenheitToCelsius(value float64) float64 { return (value - 32) * 5 / 9 }

func main() { fmt.Println(fahrenheitToCelsius(77)) }
