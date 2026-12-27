#include <iostream>
#include <list>
#include <stdexcept>
#include <unordered_map>

class MRUCache
{
    size_t capacity;
    std::list<std::pair<int, int>> entries;
    std::unordered_map<int, std::list<std::pair<int, int>>::iterator> positions;

public:
    explicit MRUCache(size_t limit) : capacity(limit)
    {
        if (limit == 0) throw std::invalid_argument("capacity must be positive");
    }

    bool get(int key, int &value)
    {
        const auto found = positions.find(key);
        if (found == positions.end()) return false;
        entries.splice(entries.end(), entries, found->second);
        value = found->second->second;
        return true;
    }

    void put(int key, int value)
    {
        const auto found = positions.find(key);
        if (found != positions.end())
        {
            found->second->second = value;
            entries.splice(entries.end(), entries, found->second);
            return;
        }
        if (entries.size() == capacity)
        {
            positions.erase(entries.back().first);
            entries.pop_back();
        }
        entries.emplace_back(key, value);
        positions[key] = std::prev(entries.end());
    }
};

int main()
{
    MRUCache cache(2);
    cache.put(1, 10);
    cache.put(2, 20);
    int value = 0;
    cache.get(1, value);
    cache.put(3, 30);
    std::cout << cache.get(2, value) << std::endl;
}
