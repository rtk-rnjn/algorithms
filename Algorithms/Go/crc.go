package main

import "fmt"

func crc32(data []byte) uint32 {
	crc := uint32(0xffffffff)
	for _, value := range data {
		crc ^= uint32(value)
		for bit := 0; bit < 8; bit++ {
			mask := -(crc & 1)
			crc = crc>>1 ^ (0xedb88320 & mask)
		}
	}
	return ^crc
}

func main() { fmt.Printf("%08x\n", crc32([]byte("123456789"))) }
