#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

struct WeightedEdge
{
    int from;
    int to;
    int weight;
};

bool bellmanFord(int vertices, const std::vector<WeightedEdge> &edges, int source,
                 std::vector<long long> &distances)
{
    if (vertices <= 0 || source < 0 || source >= vertices)
        throw std::invalid_argument("invalid vertex count or source");
    for (const auto &edge : edges)
        if (edge.from < 0 || edge.from >= vertices || edge.to < 0 || edge.to >= vertices)
            throw std::out_of_range("edge endpoint out of range");

    const long long infinity = std::numeric_limits<long long>::max() / 4;
    distances.assign(vertices, infinity);
    distances[source] = 0;
    for (int pass = 0; pass < vertices - 1; ++pass)
    {
        bool changed = false;
        for (const auto &edge : edges)
        {
            if (distances[edge.from] != infinity &&
                distances[edge.from] + edge.weight < distances[edge.to])
            {
                distances[edge.to] = distances[edge.from] + edge.weight;
                changed = true;
            }
        }
        if (!changed) break;
    }
    for (const auto &edge : edges)
        if (distances[edge.from] != infinity &&
            distances[edge.from] + edge.weight < distances[edge.to])
            return false;
    return true;
}

int main()
{
    std::vector<long long> distances;
    bool noNegativeCycle = bellmanFord(4, {{0, 1, 4}, {0, 2, 5}, {1, 2, -2}, {2, 3, 3}}, 0, distances);
    std::cout << noNegativeCycle << ": ";
    for (long long distance : distances) std::cout << distance << " ";
    std::cout << '\n';
}
