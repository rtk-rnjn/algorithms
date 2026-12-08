from __future__ import annotations

from typing import Generic, TypeVar

T = TypeVar("T")


class HashSet(Generic[T]):
    def __init__(self, bucket_count: int = 17) -> None:
        if bucket_count <= 0:
            message = "bucket_count must be positive"
            raise ValueError(message)
        self._buckets: list[list[T]] = [[] for _ in range(bucket_count)]
        self._size = 0

    def add(self, value: T) -> bool:
        bucket = self._buckets[hash(value) % len(self._buckets)]
        if value in bucket:
            return False
        bucket.append(value)
        self._size += 1
        return True

    def contains(self, value: T) -> bool:
        return value in self._buckets[hash(value) % len(self._buckets)]

    def discard(self, value: T) -> bool:
        bucket = self._buckets[hash(value) % len(self._buckets)]
        if value not in bucket:
            return False
        bucket.remove(value)
        self._size -= 1
        return True

    def __len__(self) -> int:
        return self._size


if __name__ == "__main__":
    values = HashSet[int]()
    values.add(7)
    values.add(7)
    print(values.contains(7), len(values))
