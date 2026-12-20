#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

bool floydWarshall(std::vector<std::vector<long long>> &distances)
{
    const std::size_t size = distances.size();
    for (const auto &row : distances)
        if (row.size() != size) throw std::invalid_argument("distance matrix must be square");
    const long long infinity = std::numeric_limits<long long>::max() / 4;
    for (std::size_t middle = 0; middle < size; ++middle)
        for (std::size_t start = 0; start < size; ++start)
        {
            if (distances[start][middle] == infinity) continue;
            for (std::size_t end = 0; end < size; ++end)
            {
                if (distances[middle][end] == infinity) continue;
                long long candidate = distances[start][middle] + distances[middle][end];
                if (candidate < distances[start][end]) distances[start][end] = candidate;
            }
        }
    for (std::size_t vertex = 0; vertex < size; ++vertex)
        if (distances[vertex][vertex] < 0) return false;
    return true;
}

int main()
{
    const long long infinity = std::numeric_limits<long long>::max() / 4;
    std::vector<std::vector<long long>> distances = {{0, 3, infinity}, {infinity, 0, 2}, {1, infinity, 0}};
    floydWarshall(distances);
    for (const auto &row : distances)
    {
        for (long long distance : row)
            if (distance == infinity) std::cout << "INF ";
            else std::cout << distance << " ";
        std::cout << '\n';
    }
}
