#include <algorithm>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <vector>

struct WeightedEdge
{
    int from;
    int to;
    int weight;
};

class DisjointSet
{
    std::vector<int> parent;
    std::vector<int> rank;

public:
    explicit DisjointSet(int size) : parent(size), rank(size, 0)
    {
        std::iota(parent.begin(), parent.end(), 0);
    }

    int find(int item)
    {
        if (parent[item] != item) parent[item] = find(parent[item]);
        return parent[item];
    }

    bool unite(int first, int second)
    {
        int rootA = find(first), rootB = find(second);
        if (rootA == rootB) return false;
        if (rank[rootA] < rank[rootB]) std::swap(rootA, rootB);
        parent[rootB] = rootA;
        if (rank[rootA] == rank[rootB]) ++rank[rootA];
        return true;
    }
};

std::vector<WeightedEdge> kruskal(int vertices, std::vector<WeightedEdge> edges)
{
    if (vertices < 0) throw std::invalid_argument("vertices must be non-negative");
    for (const auto &edge : edges)
        if (edge.from < 0 || edge.from >= vertices || edge.to < 0 || edge.to >= vertices)
            throw std::out_of_range("edge endpoint out of range");
    std::sort(edges.begin(), edges.end(), [](const auto &first, const auto &second) {
        return first.weight < second.weight;
    });
    DisjointSet sets(vertices);
    std::vector<WeightedEdge> selected;
    for (const auto &edge : edges)
    {
        if (sets.unite(edge.from, edge.to))
        {
            selected.push_back(edge);
            if (selected.size() == static_cast<std::size_t>(vertices - 1)) break;
        }
    }
    return selected;
}

int main()
{
    auto selected = kruskal(4, {{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 3}});
    int total = 0;
    for (const auto &edge : selected) total += edge.weight;
    std::cout << total << '\n';
}
