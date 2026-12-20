class PalindromicTree:
    def __init__(self, text: str = "") -> None:
        self._text: list[str] = []
        self._lengths = [-1, 0]
        self._links = [0, 0]
        self._edges: list[dict[str, int]] = [{}, {}]
        self._ends = [-1, -1]
        self._last = 1
        self._longest_node = 1
        for character in text:
            self.add(character)

    def add(self, character: str) -> None:
        if len(character) != 1:
            raise ValueError("add expects one character")
        position = len(self._text)
        self._text.append(character)
        current = self._last
        while position - 1 - self._lengths[current] < 0 or self._text[position - 1 - self._lengths[current]] != character:
            current = self._links[current]

        if character in self._edges[current]:
            self._last = self._edges[current][character]
            return

        node = len(self._lengths)
        self._lengths.append(self._lengths[current] + 2)
        self._links.append(1)
        self._edges.append({})
        self._ends.append(position)
        self._edges[current][character] = node

        if self._lengths[node] > 1:
            suffix = self._links[current]
            while position - 1 - self._lengths[suffix] < 0 or self._text[position - 1 - self._lengths[suffix]] != character:
                suffix = self._links[suffix]
            self._links[node] = self._edges[suffix][character]

        self._last = node
        if self._lengths[node] > self._lengths[self._longest_node]:
            self._longest_node = node

    @property
    def distinct_count(self) -> int:
        return len(self._lengths) - 2

    @property
    def longest_palindrome(self) -> str:
        length = self._lengths[self._longest_node]
        end = self._ends[self._longest_node]
        return "".join(self._text[end - length + 1 : end + 1])

    @property
    def palindromes(self) -> list[str]:
        return ["".join(self._text[end - length + 1 : end + 1]) for length, end in zip(self._lengths[2:], self._ends[2:])]


if __name__ == "__main__":
    tree = PalindromicTree("ababa")
    print(tree.distinct_count, tree.longest_palindrome, tree.palindromes)
