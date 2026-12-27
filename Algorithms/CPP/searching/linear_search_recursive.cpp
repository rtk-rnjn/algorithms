#include <iostream>
#include <vector>

using namespace std;

int linear_search_recursive(const vector<int> &values, int target, size_t index = 0)
{
    if (index == values.size())
    {
        return -1;
    }
    if (values[index] == target)
    {
        return static_cast<int>(index);
    }
    return linear_search_recursive(values, target, index + 1);
}

int main()
{
    vector<int> values = {2, 4, 6, 8};
    cout << linear_search_recursive(values, 6) << endl;
}
