#include <cstddef>
#include <iostream>
#include <list>
#include <stdexcept>
#include <vector>

class HashSet
{
    std::vector<std::list<int>> buckets;
    std::size_t count = 0;

    std::size_t indexFor(int value) const
    {
        return static_cast<std::size_t>(value) % buckets.size();
    }

public:
    explicit HashSet(std::size_t bucketCount = 17) : buckets(bucketCount)
    {
        if (bucketCount == 0) throw std::invalid_argument("bucket count must be positive");
    }
    bool add(int value)
    {
        std::list<int> &bucket = buckets[indexFor(value)];
        for (int item : bucket) if (item == value) return false;
        bucket.push_back(value);
        ++count;
        return true;
    }
    bool contains(int value) const
    {
        for (int item : buckets[indexFor(value)]) if (item == value) return true;
        return false;
    }
    bool remove(int value)
    {
        std::list<int> &bucket = buckets[indexFor(value)];
        for (auto item = bucket.begin(); item != bucket.end(); ++item)
            if (*item == value)
            {
                bucket.erase(item);
                --count;
                return true;
            }
        return false;
    }
};

int main()
{
    HashSet values;
    values.add(7);
    std::cout << values.contains(7) << std::endl;
}
