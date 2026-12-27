#include <iostream>
#include <vector>

int replace_element(std::vector<int> &values, int target, int replacement)
{
    int count = 0;
    for (int &value : values)
    {
        if (value == target)
        {
            value = replacement;
            ++count;
        }
    }
    return count;
}

int main()
{
    std::vector<int> values = {1, 2, 3, 4, 3};
    std::cout << replace_element(values, 3, 7) << std::endl;
}
