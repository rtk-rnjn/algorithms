#include <cstddef>
#include <iostream>
#include <stdexcept>

class Vector
{
    int *items;
    std::size_t size = 0;
    std::size_t capacity;

public:
    explicit Vector(std::size_t initialCapacity = 4)
        : items(initialCapacity == 0 ? nullptr : new int[initialCapacity]), capacity(initialCapacity)
    {
        if (initialCapacity == 0) throw std::invalid_argument("capacity must be positive");
    }
    ~Vector()
    {
        delete[] items;
    }
    void pushBack(int value)
    {
        if (size == capacity)
        {
            std::size_t nextCapacity = capacity * 2;
            int *expanded = new int[nextCapacity];
            for (std::size_t i = 0; i < size; ++i) expanded[i] = items[i];
            delete[] items;
            items = expanded;
            capacity = nextCapacity;
        }
        items[size++] = value;
    }
    int at(std::size_t index) const
    {
        if (index >= size) throw std::out_of_range("index out of range");
        return items[index];
    }
    std::size_t length() const
    {
        return size;
    }
};

int main()
{
    Vector values;
    values.pushBack(3);
    values.pushBack(5);
    std::cout << values.at(1) << std::endl;
}
