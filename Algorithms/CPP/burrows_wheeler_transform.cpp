#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

struct BwtResult
{
    std::string transformed;
    std::size_t primaryIndex;
};

BwtResult burrowsWheelerTransform(const std::string &text)
{
    const std::size_t size = text.size();
    if (size == 0) return {"", 0};
    std::vector<std::size_t> order(size);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](std::size_t first, std::size_t second) {
        return text[first] < text[second];
    });

    std::vector<int> classes(size, 0);
    for (std::size_t rank = 1; rank < size; ++rank)
    {
        std::size_t previous = order[rank - 1], current = order[rank];
        classes[current] = classes[previous] + (text[previous] != text[current]);
    }
    for (std::size_t length = 1; length < size; length *= 2)
    {
        std::sort(order.begin(), order.end(), [&](std::size_t first, std::size_t second) {
            return std::pair{classes[first], classes[(first + length) % size]} <
                   std::pair{classes[second], classes[(second + length) % size]};
        });
        std::vector<int> nextClasses(size, 0);
        for (std::size_t rank = 1; rank < size; ++rank)
        {
            std::size_t previous = order[rank - 1], current = order[rank];
            bool differs = classes[previous] != classes[current] ||
                           classes[(previous + length) % size] != classes[(current + length) % size];
            nextClasses[current] = nextClasses[previous] + differs;
        }
        classes = std::move(nextClasses);
    }

    std::string transformed;
    transformed.reserve(size);
    std::size_t primaryIndex = 0;
    for (std::size_t rank = 0; rank < size; ++rank)
    {
        if (order[rank] == 0) primaryIndex = rank;
        transformed.push_back(text[(order[rank] + size - 1) % size]);
    }
    return {transformed, primaryIndex};
}

int main()
{
    auto result = burrowsWheelerTransform("banana");
    std::cout << result.transformed << " " << result.primaryIndex << '\n';
}
