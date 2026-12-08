package main

import "fmt"

func hanoiTower(disks int, source string, destination string, auxiliary string) {
	if disks == 0 {
		return
	}
	hanoiTower(disks-1, source, auxiliary, destination)
	fmt.Printf("Move disk %d from %s to %s\n", disks, source, destination)
	hanoiTower(disks-1, auxiliary, destination, source)
}

func main() { hanoiTower(3, "A", "C", "B") }
