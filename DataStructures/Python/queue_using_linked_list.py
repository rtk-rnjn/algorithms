from __future__ import annotations

from typing import Generic, TypeVar

T = TypeVar("T")


class Node(Generic[T]):
    def __init__(self, value: T) -> None:
        self.value = value
        self.next: Node[T] | None = None


class Queue(Generic[T]):
    def __init__(self) -> None:
        self._front: Node[T] | None = None
        self._rear: Node[T] | None = None
        self._size = 0

    def enqueue(self, value: T) -> None:
        node = Node(value)
        if self._rear is None:
            self._front = node
        else:
            self._rear.next = node
        self._rear = node
        self._size += 1

    def dequeue(self) -> T:
        if self._front is None:
            message = "queue is empty"
            raise IndexError(message)
        value = self._front.value
        self._front = self._front.next
        if self._front is None:
            self._rear = None
        self._size -= 1
        return value

    def __len__(self) -> int:
        return self._size


if __name__ == "__main__":
    queue = Queue[str]()
    queue.enqueue("first")
    print(queue.dequeue())
