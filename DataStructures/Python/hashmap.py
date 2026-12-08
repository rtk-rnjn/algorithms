from __future__ import annotations

from typing import Generic, TypeVar

K = TypeVar("K")
V = TypeVar("V")


class HashMap(Generic[K, V]):
    def __init__(self, bucket_count: int = 17) -> None:
        if bucket_count <= 0:
            message = "bucket_count must be positive"
            raise ValueError(message)
        self._buckets: list[list[tuple[K, V]]] = [[] for _ in range(bucket_count)]
        self._size = 0

    def put(self, key: K, value: V) -> None:
        bucket = self._buckets[hash(key) % len(self._buckets)]
        for index, (existing_key, _) in enumerate(bucket):
            if existing_key == key:
                bucket[index] = (key, value)
                return
        bucket.append((key, value))
        self._size += 1

    def get(self, key: K) -> V:
        bucket = self._buckets[hash(key) % len(self._buckets)]
        for existing_key, value in bucket:
            if existing_key == key:
                return value
        message = "key not found"
        raise KeyError(message)

    def remove(self, key: K) -> V:
        bucket = self._buckets[hash(key) % len(self._buckets)]
        for index, (existing_key, value) in enumerate(bucket):
            if existing_key == key:
                del bucket[index]
                self._size -= 1
                return value
        message = "key not found"
        raise KeyError(message)

    def __len__(self) -> int:
        return self._size


if __name__ == "__main__":
    values = HashMap[str, int]()
    values.put("answer", 42)
    print(values.get("answer"))
