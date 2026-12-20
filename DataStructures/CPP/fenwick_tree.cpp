#include <iostream>
#include <stdexcept>
#include <vector>

class FenwickTree
{
    std::vector<long long> tree;

    void checkIndex(std::size_t index) const
    {
        if (index + 1 >= tree.size()) throw std::out_of_range("index out of range");
    }

public:
    explicit FenwickTree(std::size_t size) : tree(size + 1, 0) {}

    explicit FenwickTree(const std::vector<int> &values) : FenwickTree(values.size())
    {
        for (std::size_t i = 0; i < values.size(); ++i) add(i, values[i]);
    }

    void add(std::size_t index, long long delta)
    {
        checkIndex(index);
        for (std::size_t i = index + 1; i < tree.size(); i += i & -i) tree[i] += delta;
    }

    long long prefixSum(std::size_t end) const
    {
        checkIndex(end);
        long long total = 0;
        for (std::size_t i = end + 1; i > 0; i -= i & -i) total += tree[i];
        return total;
    }

    long long rangeSum(std::size_t start, std::size_t end) const
    {
        if (start > end || end + 1 >= tree.size()) throw std::out_of_range("invalid query range");
        return prefixSum(end) - (start == 0 ? 0 : prefixSum(start - 1));
    }
};

int main()
{
    FenwickTree tree(std::vector<int>{1, 2, 3, 4});
    std::cout << tree.rangeSum(1, 3) << '\n';
}
