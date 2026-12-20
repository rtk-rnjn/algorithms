from __future__ import annotations

from typing import TypeVar

T = TypeVar("T")


class _Node[T]:
    def __init__(self, value: T) -> None:
        self.value = value
        self.left: _Node[T] | None = None
        self.right: _Node[T] | None = None


class BinarySearchTree[T]:
    def __init__(self) -> None:
        self._root: _Node[T] | None = None

    def insert(self, value: T) -> None:
        if self._root is None:
            self._root = _Node(value)
            return
        node = self._root
        while True:
            if value == node.value:
                return
            side = "left" if value < node.value else "right"
            child = getattr(node, side)
            if child is None:
                setattr(node, side, _Node(value))
                return
            node = child

    def contains(self, value: T) -> bool:
        node = self._root
        while node is not None:
            if value == node.value:
                return True
            node = node.left if value < node.value else node.right
        return False

    def inorder(self) -> list[T]:
        values: list[T] = []

        def visit(node: _Node[T] | None) -> None:
            if node is not None:
                visit(node.left)
                values.append(node.value)
                visit(node.right)

        visit(self._root)
        return values


if __name__ == "__main__":
    tree = BinarySearchTree[int]()
    for item in (5, 3, 7, 3):
        tree.insert(item)
    print(tree.inorder())
