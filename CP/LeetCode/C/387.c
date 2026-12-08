#include <assert.h>
#include <string.h>

int firstUniqChar(char *value)
{
    int counts[256] = {0};
    size_t length = strlen(value);
    for (size_t i = 0; i < length; i++)
    {
        counts[(unsigned char)value[i]]++;
    }
    for (size_t i = 0; i < length; i++)
    {
        if (counts[(unsigned char)value[i]] == 1)
        {
            return (int)i;
        }
    }
    return -1;
}

int main(void)
{
    char first[] = "leetcode";
    char second[] = "loveleetcode";
    char none[] = "aabb";
    assert(firstUniqChar(first) == 0);
    assert(firstUniqChar(second) == 2);
    assert(firstUniqChar(none) == -1);
    return 0;
}
