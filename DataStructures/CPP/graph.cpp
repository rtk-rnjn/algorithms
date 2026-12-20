#include <iostream>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

class Graph
{
    std::vector<std::vector<std::pair<int, int>>> adjacency;
    bool directed;

    void checkVertex(int vertex) const
    {
        if (vertex < 0 || static_cast<std::size_t>(vertex) >= adjacency.size())
            throw std::out_of_range("vertex out of range");
    }

public:
    explicit Graph(int vertices, bool isDirected = false) : adjacency(vertices < 0 ? 0 : vertices), directed(isDirected)
    {
        if (vertices < 0) throw std::invalid_argument("vertices must be non-negative");
    }

    void addEdge(int source, int destination, int weight = 1)
    {
        checkVertex(source);
        checkVertex(destination);
        adjacency[source].emplace_back(destination, weight);
        if (!directed) adjacency[destination].emplace_back(source, weight);
    }

    const std::vector<std::pair<int, int>> &neighbors(int vertex) const
    {
        checkVertex(vertex);
        return adjacency[vertex];
    }

    std::vector<int> breadthFirstSearch(int start) const
    {
        checkVertex(start);
        std::vector<bool> visited(adjacency.size(), false);
        std::vector<int> order;
        std::queue<int> queue;
        visited[start] = true;
        queue.push(start);
        while (!queue.empty())
        {
            int vertex = queue.front();
            queue.pop();
            order.push_back(vertex);
            for (const auto &[neighbor, weight] : adjacency[vertex])
            {
                (void)weight;
                if (!visited[neighbor])
                {
                    visited[neighbor] = true;
                    queue.push(neighbor);
                }
            }
        }
        return order;
    }
};

int main()
{
    Graph graph(3);
    graph.addEdge(0, 1, 4);
    for (int vertex : graph.breadthFirstSearch(0)) std::cout << vertex << " ";
    std::cout << '\n';
}
