#include <iostream>
#include <utility>
#include <vector>

using namespace std;

void odd_even_sort(vector<int> &values)
{
    bool sorted = false;
    while (!sorted)
    {
        sorted = true;
        for (size_t i = 1; i + 1 < values.size(); i += 2)
        {
            if (values[i] > values[i + 1])
            {
                swap(values[i], values[i + 1]);
                sorted = false;
            }
        }
        for (size_t i = 0; i + 1 < values.size(); i += 2)
        {
            if (values[i] > values[i + 1])
            {
                swap(values[i], values[i + 1]);
                sorted = false;
            }
        }
    }
}

int main()
{
    vector<int> values = {5, 3, 2, 4, 1};
    odd_even_sort(values);
    for (int value : values)
    {
        cout << value << " ";
    }
    cout << endl;
}
