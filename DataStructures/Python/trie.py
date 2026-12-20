class _Node:
    def __init__(self) -> None:
        self.children: dict[str, _Node] = {}
        self.terminal = False


class Trie:
    def __init__(self) -> None:
        self._root = _Node()

    def insert(self, word: str) -> None:
        node = self._root
        for character in word:
            node = node.children.setdefault(character, _Node())
        node.terminal = True

    def search(self, word: str) -> bool:
        node = self._find(word)
        return node is not None and node.terminal

    def starts_with(self, prefix: str) -> bool:
        return self._find(prefix) is not None

    def _find(self, text: str) -> _Node | None:
        node = self._root
        for character in text:
            node = node.children.get(character)
            if node is None:
                return None
        return node


if __name__ == "__main__":
    trie = Trie()
    trie.insert("tree")
    print(trie.search("tree"), trie.starts_with("tr"))
