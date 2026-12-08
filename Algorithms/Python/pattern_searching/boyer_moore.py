from __future__ import annotations


def boyer_moore(text: str, pattern: str) -> int:
    if not pattern:
        return 0

    last_occurrence = {character: index for index, character in enumerate(pattern)}
    start = 0
    while start + len(pattern) <= len(text):
        index = len(pattern) - 1
        while index >= 0 and pattern[index] == text[start + index]:
            index -= 1
        if index < 0:
            return start
        previous = last_occurrence.get(text[start + index], -1)
        start += max(1, index - previous)
    return -1


if __name__ == "__main__":
    print(boyer_moore("HERE IS A SIMPLE EXAMPLE", "EXAMPLE"))
