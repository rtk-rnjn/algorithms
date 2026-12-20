#include <iostream>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

struct WeightedEdge
{
    int from;
    int to;
    int weight;
};

std::vector<long long> dijkstra(int vertices, const std::vector<WeightedEdge> &edges, int source)
{
    if (vertices <= 0 || source < 0 || source >= vertices)
        throw std::invalid_argument("invalid vertex count or source");
    std::vector<std::vector<std::pair<int, int>>> adjacency(vertices);
    for (const auto &edge : edges)
    {
        if (edge.from < 0 || edge.from >= vertices || edge.to < 0 || edge.to >= vertices)
            throw std::out_of_range("edge endpoint out of range");
        if (edge.weight < 0) throw std::invalid_argument("Dijkstra requires non-negative edge weights");
        adjacency[edge.from].emplace_back(edge.to, edge.weight);
    }

    const long long infinity = std::numeric_limits<long long>::max() / 4;
    std::vector<long long> distances(vertices, infinity);
    using QueueItem = std::pair<long long, int>;
    std::priority_queue<QueueItem, std::vector<QueueItem>, std::greater<QueueItem>> queue;
    distances[source] = 0;
    queue.emplace(0, source);
    while (!queue.empty())
    {
        auto [distance, vertex] = queue.top();
        queue.pop();
        if (distance != distances[vertex]) continue;
        for (const auto &[neighbor, weight] : adjacency[vertex])
        {
            long long candidate = distance + weight;
            if (candidate < distances[neighbor])
            {
                distances[neighbor] = candidate;
                queue.emplace(candidate, neighbor);
            }
        }
    }
    return distances;
}

int main()
{
    auto distances = dijkstra(5, {{0, 1, 4}, {0, 2, 1}, {2, 1, 2}, {1, 3, 1}}, 0);
    for (long long distance : distances)
        if (distance == std::numeric_limits<long long>::max() / 4) std::cout << "INF ";
        else std::cout << distance << " ";
    std::cout << '\n';
}
