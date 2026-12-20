#include <iostream>
#include <numeric>
#include <stdexcept>
#include <vector>

class UnionFind
{
    std::vector<int> parent;
    std::vector<int> rank;
    int componentCount;

    void check(int item) const
    {
        if (item < 0 || static_cast<std::size_t>(item) >= parent.size())
            throw std::out_of_range("item out of range");
    }

public:
    explicit UnionFind(int size) : parent(size < 0 ? 0 : size), rank(size < 0 ? 0 : size), componentCount(size)
    {
        if (size < 0) throw std::invalid_argument("size must be non-negative");
        std::iota(parent.begin(), parent.end(), 0);
    }

    int find(int item)
    {
        check(item);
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
        --componentCount;
        return true;
    }

    bool connected(int first, int second) { return find(first) == find(second); }
    int components() const { return componentCount; }
};

int main()
{
    UnionFind groups(5);
    groups.unite(0, 1);
    std::cout << groups.connected(0, 1) << " " << groups.components() << '\n';
}
