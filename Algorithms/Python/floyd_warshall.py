from __future__ import annotations

import math


def floyd_warshall(
    distances: list[list[int | float]],
) -> tuple[list[list[int | float]], bool]:
    size = len(distances)
    if any(len(row) != size for row in distances):
        raise ValueError("distance matrix must be square")
    result = [row.copy() for row in distances]
    for middle in range(size):
        for start in range(size):
            if result[start][middle] == math.inf:
                continue
            for end in range(size):
                if result[middle][end] == math.inf:
                    continue
                result[start][end] = min(
                    result[start][end],
                    result[start][middle] + result[middle][end],
                )
    return result, all(result[vertex][vertex] >= 0 for vertex in range(size))


if __name__ == "__main__":
    infinity = math.inf
    matrix = [[0, 3, infinity], [infinity, 0, 2], [1, infinity, 0]]
    print(floyd_warshall(matrix)[0])
