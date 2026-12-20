#include <iostream>
#include <stdexcept>
#include <utility>
#include <vector>

class BinaryHeap
{
    std::vector<int> items;
    bool minimum;

    bool before(int first, int second) const
    {
        return minimum ? first < second : first > second;
    }

    void siftDown(std::size_t parent)
    {
        while (2 * parent + 1 < items.size())
        {
            std::size_t child = 2 * parent + 1;
            if (child + 1 < items.size() && before(items[child + 1], items[child])) ++child;
            if (!before(items[child], items[parent])) break;
            std::swap(items[child], items[parent]);
            parent = child;
        }
    }

public:
    explicit BinaryHeap(bool isMinimum = true) : minimum(isMinimum) {}

    void push(int value)
    {
        items.push_back(value);
        std::size_t child = items.size() - 1;
        while (child > 0)
        {
            std::size_t parent = (child - 1) / 2;
            if (!before(items[child], items[parent])) break;
            std::swap(items[child], items[parent]);
            child = parent;
        }
    }

    int peek() const
    {
        if (items.empty()) throw std::out_of_range("heap is empty");
        return items.front();
    }

    int pop()
    {
        if (items.empty()) throw std::out_of_range("heap is empty");
        int root = items.front();
        items.front() = items.back();
        items.pop_back();
        if (!items.empty()) siftDown(0);
        return root;
    }

    bool empty() const { return items.empty(); }
};

int main()
{
    BinaryHeap heap;
    for (int value : {5, 2, 8, 1}) heap.push(value);
    while (!heap.empty()) std::cout << heap.pop() << " ";
    std::cout << '\n';
}
