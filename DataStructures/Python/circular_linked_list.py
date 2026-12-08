from __future__ import annotations


class Node:
    def __init__(self, value: int) -> None:
        self.value = value
        self.next: Node | None = None


class CircularLinkedList:
    def __init__(self) -> None:
        self.tail: Node | None = None
        self.size = 0

    def append(self, value: int) -> None:
        node = Node(value)
        if self.tail is None:
            node.next = node
        else:
            node.next = self.tail.next
            self.tail.next = node
        self.tail = node
        self.size += 1

    def remove(self, value: int) -> bool:
        if self.tail is None:
            return False
        previous = self.tail
        current = self.tail.next
        for _ in range(self.size):
            if current is not None and current.value == value:
                if self.size == 1:
                    self.tail = None
                else:
                    previous.next = current.next
                    if current is self.tail:
                        self.tail = previous
                self.size -= 1
                return True
            previous = current  # type: ignore[assignment]
            current = current.next if current is not None else None
        return False

    def values(self) -> list[int]:
        result = []
        current = self.tail.next if self.tail is not None else None
        for _ in range(self.size):
            if current is not None:
                result.append(current.value)
                current = current.next
        return result


if __name__ == "__main__":
    linked = CircularLinkedList()
    for value in (1, 2, 3):
        linked.append(value)
    print(linked.values())
