#include <assert.h>
#include <stdbool.h>
#include <stddef.h>

int maxDepth(char *value)
{
    int depth = 0;
    int maximum = 0;
    for (size_t i = 0; value[i] != '\0'; i++)
    {
        if (value[i] == '(')
        {
            depth++;
            if (depth > maximum)
            {
                maximum = depth;
            }
        }
        else if (value[i] == ')')
        {
            depth--;
        }
    }
    return maximum;
}

int main(void)
{
    char expression[] = "(1+(2*3)+((8)/4))+1";
    char plain[] = "1";
    assert(maxDepth(expression) == 3);
    assert(maxDepth(plain) == 0);
    return 0;
}
