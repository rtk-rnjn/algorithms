from __future__ import annotations


class Node:
    def __init__(self, value: int, next_node: Node | None = None) -> None:
        self.value = value
        self.next = next_node


def reverse(head: Node | None) -> Node | None:
    previous = None
    current = head
    while current is not None:
        following = current.next
        current.next = previous
        previous = current
        current = following
    return previous


def values(head: Node | None) -> list[int]:
    result = []
    while head is not None:
        result.append(head.value)
        head = head.next
    return result


if __name__ == "__main__":
    head = Node(1, Node(2, Node(3)))
    print(values(reverse(head)))
