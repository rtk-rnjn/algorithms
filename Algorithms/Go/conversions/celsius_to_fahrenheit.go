package main

import "fmt"

func celsiusToFahrenheit(value float64) float64 { return value*9/5 + 32 }

func main() { fmt.Println(celsiusToFahrenheit(25)) }
