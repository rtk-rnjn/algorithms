#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int lyndon_factorization(const char *text, char ***factors_out, size_t *count_out)
{
    if (factors_out == NULL || count_out == NULL) return 0;
    size_t size = strlen(text);
    char **factors = size ? calloc(size, sizeof(char *)) : NULL;
    if (size && factors == NULL) return 0;
    size_t count = 0, start = 0;
    while (start < size)
    {
        size_t scan = start + 1, candidate = start;
        while (scan < size && text[candidate] <= text[scan])
        {
            if (text[candidate] < text[scan]) candidate = start;
            else ++candidate;
            ++scan;
        }
        size_t factor_length = scan - candidate;
        while (start <= candidate)
        {
            factors[count] = malloc(factor_length + 1);
            if (factors[count] == NULL)
            {
                for (size_t i = 0; i < count; ++i) free(factors[i]);
                free(factors);
                return 0;
            }
            memcpy(factors[count], text + start, factor_length);
            factors[count][factor_length] = '\0';
            ++count;
            start += factor_length;
        }
    }
    *factors_out = factors;
    *count_out = count;
    return 1;
}

void free_factors(char **factors, size_t count)
{
    for (size_t i = 0; i < count; ++i) free(factors[i]);
    free(factors);
}

int main(void)
{
    char **factors;
    size_t count;
    if (!lyndon_factorization("banana", &factors, &count)) return 1;
    for (size_t i = 0; i < count; ++i) printf("%s ", factors[i]);
    printf("\n");
    free_factors(factors, count);
    return 0;
}
