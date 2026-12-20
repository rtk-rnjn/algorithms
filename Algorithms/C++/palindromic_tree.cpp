#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

class PalindromicTree
{
    std::string text;
    std::vector<int> lengths{-1, 0};
    std::vector<int> links{0, 0};
    std::vector<std::unordered_map<char, int>> edges = std::vector<std::unordered_map<char, int>>(2);
    std::vector<int> ends{-1, -1};
    int last = 1;
    int longestNode = 1;

public:
    explicit PalindromicTree(const std::string &initialText = "")
    {
        for (char character : initialText) add(character);
    }

    void add(char character)
    {
        int position = static_cast<int>(text.size());
        text.push_back(character);
        int current = last;
        while (position - 1 - lengths[current] < 0 ||
               text[position - 1 - lengths[current]] != character)
            current = links[current];
        auto existing = edges[current].find(character);
        if (existing != edges[current].end())
        {
            last = existing->second;
            return;
        }

        int node = static_cast<int>(lengths.size());
        lengths.push_back(lengths[current] + 2);
        links.push_back(1);
        edges.emplace_back();
        ends.push_back(position);
        edges[current][character] = node;
        if (lengths[node] > 1)
        {
            int suffix = links[current];
            while (position - 1 - lengths[suffix] < 0 ||
                   text[position - 1 - lengths[suffix]] != character)
                suffix = links[suffix];
            links[node] = edges[suffix].at(character);
        }
        last = node;
        if (lengths[node] > lengths[longestNode]) longestNode = node;
    }

    std::size_t distinctCount() const { return lengths.size() - 2; }

    std::string longestPalindrome() const
    {
        int length = lengths[longestNode], end = ends[longestNode];
        return text.substr(static_cast<std::size_t>(end - length + 1), static_cast<std::size_t>(length));
    }

    std::vector<std::string> palindromes() const
    {
        std::vector<std::string> result;
        for (std::size_t node = 2; node < lengths.size(); ++node)
            result.push_back(text.substr(static_cast<std::size_t>(ends[node] - lengths[node] + 1),
                                         static_cast<std::size_t>(lengths[node])));
        return result;
    }
};

int main()
{
    PalindromicTree tree("ababa");
    std::cout << tree.distinctCount() << " " << tree.longestPalindrome() << '\n';
}
