from collections import deque


class Graph:
    def __init__(self, vertices: int, *, directed: bool = False) -> None:
        if vertices < 0:
            raise ValueError("vertices must be non-negative")
        self._adjacency: list[list[tuple[int, int]]] = [[] for _ in range(vertices)]
        self._directed = directed

    def add_edge(self, source: int, destination: int, weight: int = 1) -> None:
        self._check_vertex(source)
        self._check_vertex(destination)
        self._adjacency[source].append((destination, weight))
        if not self._directed:
            self._adjacency[destination].append((source, weight))

    def neighbors(self, vertex: int) -> list[tuple[int, int]]:
        self._check_vertex(vertex)
        return self._adjacency[vertex].copy()

    def breadth_first_search(self, start: int) -> list[int]:
        self._check_vertex(start)
        visited = {start}
        order: list[int] = []
        queue = deque([start])
        while queue:
            vertex = queue.popleft()
            order.append(vertex)
            for neighbor, _ in self._adjacency[vertex]:
                if neighbor not in visited:
                    visited.add(neighbor)
                    queue.append(neighbor)
        return order

    def _check_vertex(self, vertex: int) -> None:
        if not 0 <= vertex < len(self._adjacency):
            raise IndexError("vertex out of range")


if __name__ == "__main__":
    graph = Graph(3)
    graph.add_edge(0, 1, 4)
    print(graph.breadth_first_search(0))
