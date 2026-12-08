#include <algorithm>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class Solution
{
public:
    std::vector<std::vector<std::string>> groupAnagrams(const std::vector<std::string> &words)
    {
        std::unordered_map<std::string, std::vector<std::string>> groups;
        for (const std::string &word : words)
        {
            std::string key = word;
            std::sort(key.begin(), key.end());
            groups[key].push_back(word);
        }
        std::vector<std::vector<std::string>> result;
        for (auto &group : groups) result.push_back(std::move(group.second));
        return result;
    }
};
