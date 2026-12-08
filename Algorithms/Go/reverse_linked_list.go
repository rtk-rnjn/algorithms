package main

import "fmt"

type Node struct {
	value int
	next  *Node
}

func reverse(head *Node) *Node {
	var previous *Node
	current := head
	for current != nil {
		following := current.next
		current.next = previous
		previous = current
		current = following
	}
	return previous
}
func printList(head *Node) {
	for node := head; node != nil; node = node.next {
		fmt.Printf("%d -> ", node.value)
	}
	fmt.Println("nil")
}

func main() { head := &Node{1, &Node{2, &Node{3, nil}}}; printList(reverse(head)) }
