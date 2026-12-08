from __future__ import annotations


class Node:
    def __init__(self, value: int) -> None:
        self.value = value
        self.next: Node | None = None
        self.previous: Node | None = None


class DoublyCircularLinkedList:
    def __init__(self) -> None:
        self.head: Node | None = None
        self.size = 0

    def append(self, value: int) -> None:
        node = Node(value)
        if self.head is None:
            node.next = node
            node.previous = node
            self.head = node
        else:
            tail = self.head.previous
            node.next = self.head
            node.previous = tail
            if tail is not None:
                tail.next = node
            self.head.previous = node
        self.size += 1

    def remove(self, value: int) -> bool:
        current = self.head
        for _ in range(self.size):
            if current is not None and current.value == value:
                if self.size == 1:
                    self.head = None
                else:
                    previous = current.previous
                    following = current.next
                    if previous is not None:
                        previous.next = following
                    if following is not None:
                        following.previous = previous
                    if current is self.head:
                        self.head = following
                self.size -= 1
                return True
            current = current.next if current is not None else None
        return False

    def values(self) -> list[int]:
        result = []
        current = self.head
        for _ in range(self.size):
            if current is not None:
                result.append(current.value)
                current = current.next
        return result


if __name__ == "__main__":
    linked = DoublyCircularLinkedList()
    linked.append(3)
    linked.append(5)
    print(linked.values())
