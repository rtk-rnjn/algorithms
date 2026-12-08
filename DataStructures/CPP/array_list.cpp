#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

class ArrayList
{
    std::vector<int> items;

public:
    void add(int value)
    {
        items.push_back(value);
    }
    void insert(std::size_t index, int value)
    {
        if (index > items.size()) throw std::out_of_range("index out of range");
        items.insert(items.begin() + static_cast<std::ptrdiff_t>(index), value);
    }
    int remove(std::size_t index)
    {
        if (index >= items.size()) throw std::out_of_range("index out of range");
        int value = items[index];
        items.erase(items.begin() + static_cast<std::ptrdiff_t>(index));
        return value;
    }
    int get(std::size_t index) const
    {
        if (index >= items.size()) throw std::out_of_range("index out of range");
        return items[index];
    }
    std::size_t size() const
    {
        return items.size();
    }
};

int main()
{
    ArrayList values;
    values.add(10);
    values.insert(0, 5);
    std::cout << values.get(1) << std::endl;
}
