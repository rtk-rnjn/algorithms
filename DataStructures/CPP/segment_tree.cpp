#include <iostream>
#include <stdexcept>
#include <vector>

class SegmentTree
{
    std::size_t size;
    std::vector<long long> tree;

    void build(const std::vector<int> &values, std::size_t node, std::size_t left, std::size_t right)
    {
        if (left == right)
        {
            tree[node] = values[left];
            return;
        }
        std::size_t middle = (left + right) / 2;
        build(values, node * 2, left, middle);
        build(values, node * 2 + 1, middle + 1, right);
        tree[node] = tree[node * 2] + tree[node * 2 + 1];
    }

    void update(std::size_t node, std::size_t left, std::size_t right, std::size_t index, int value)
    {
        if (left == right)
        {
            tree[node] = value;
            return;
        }
        std::size_t middle = (left + right) / 2;
        if (index <= middle) update(node * 2, left, middle, index, value);
        else update(node * 2 + 1, middle + 1, right, index, value);
        tree[node] = tree[node * 2] + tree[node * 2 + 1];
    }

    long long query(std::size_t node, std::size_t left, std::size_t right,
                    std::size_t start, std::size_t end) const
    {
        if (start <= left && right <= end) return tree[node];
        std::size_t middle = (left + right) / 2;
        long long result = 0;
        if (start <= middle) result += query(node * 2, left, middle, start, end);
        if (end > middle) result += query(node * 2 + 1, middle + 1, right, start, end);
        return result;
    }

    void checkIndex(std::size_t index) const
    {
        if (index >= size) throw std::out_of_range("index out of range");
    }

public:
    explicit SegmentTree(const std::vector<int> &values)
        : size(values.size()), tree(values.empty() ? 0 : 4 * values.size())
    {
        if (size) build(values, 1, 0, size - 1);
    }

    void update(std::size_t index, int value)
    {
        checkIndex(index);
        update(1, 0, size - 1, index, value);
    }

    long long query(std::size_t start, std::size_t end) const
    {
        if (start > end || end >= size) throw std::out_of_range("invalid query range");
        return query(1, 0, size - 1, start, end);
    }
};

int main()
{
    SegmentTree tree({1, 2, 3, 4});
    std::cout << tree.query(1, 3) << '\n';
}
