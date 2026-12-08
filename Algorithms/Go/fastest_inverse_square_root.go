package main

import (
	"fmt"
	"math"
)

func fastInverseSquareRoot(value float32) float32 {
	if value <= 0 {
		return float32(math.NaN())
	}
	half := value * 0.5
	bits := math.Float32bits(value)
	estimate := math.Float32frombits(0x5f3759df - (bits >> 1))
	return estimate * (1.5 - half*estimate*estimate)
}

func main() { fmt.Println(fastInverseSquareRoot(4)) }
