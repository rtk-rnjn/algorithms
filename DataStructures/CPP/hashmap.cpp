#include <cstddef>
#include <iostream>
#include <list>
#include <stdexcept>
#include <utility>
#include <vector>

class HashMap
{
    std::vector<std::list<std::pair<int, int>>> buckets;
    std::size_t count = 0;
    std::size_t indexFor(int key) const
    {
        return static_cast<std::size_t>(key) % buckets.size();
    }

public:
    explicit HashMap(std::size_t bucketCount = 17) : buckets(bucketCount)
    {
        if (bucketCount == 0) throw std::invalid_argument("bucket count must be positive");
    }
    void put(int key, int value)
    {
        auto &bucket = buckets[indexFor(key)];
        for (auto &entry : bucket)
        {
            if (entry.first == key)
            {
                entry.second = value;
                return;
            }
        }
        bucket.emplace_back(key, value);
        ++count;
    }
    int get(int key) const
    {
        for (const auto &entry : buckets[indexFor(key)]) if (entry.first == key) return entry.second;
        throw std::out_of_range("key not found");
    }
    bool remove(int key)
    {
        auto &bucket = buckets[indexFor(key)];
        for (auto item = bucket.begin(); item != bucket.end(); ++item)
            if (item->first == key)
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
    HashMap values;
    values.put(7, 42);
    std::cout << values.get(7) << std::endl;
}
