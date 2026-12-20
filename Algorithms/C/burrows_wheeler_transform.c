#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    size_t index;
    int first;
    int second;
} Rotation;

static int compare_rotations(const void *first, const void *second)
{
    const Rotation *a = first;
    const Rotation *b = second;
    if (a->first != b->first) return (a->first > b->first) - (a->first < b->first);
    return (a->second > b->second) - (a->second < b->second);
}

char *burrows_wheeler_transform(const char *text, size_t *primary_index)
{
    if (primary_index == NULL) return NULL;
    size_t size = strlen(text);
    char *transformed = malloc(size + 1);
    if (transformed == NULL) return NULL;
    transformed[size] = '\0';
    if (size == 0)
    {
        *primary_index = 0;
        return transformed;
    }

    Rotation *rotations = malloc(size * sizeof(Rotation));
    int *classes = malloc(size * sizeof(int));
    int *next_classes = malloc(size * sizeof(int));
    if (rotations == NULL || classes == NULL || next_classes == NULL)
    {
        free(transformed);
        free(rotations);
        free(classes);
        free(next_classes);
        return NULL;
    }
    for (size_t i = 0; i < size; ++i)
        rotations[i] = (Rotation){i, (unsigned char)text[i], 0};
    qsort(rotations, size, sizeof(Rotation), compare_rotations);
    classes[rotations[0].index] = 0;
    for (size_t rank = 1; rank < size; ++rank)
    {
        size_t previous = rotations[rank - 1].index, current = rotations[rank].index;
        classes[current] = classes[previous] + (text[previous] != text[current]);
    }

    for (size_t length = 1; length < size; length *= 2)
    {
        for (size_t i = 0; i < size; ++i)
            rotations[i] = (Rotation){i, classes[i], classes[(i + length) % size]};
        qsort(rotations, size, sizeof(Rotation), compare_rotations);
        size_t previous = rotations[0].index;
        next_classes[previous] = 0;
        for (size_t rank = 1; rank < size; ++rank)
        {
            size_t current = rotations[rank].index;
            int differs = rotations[rank - 1].first != rotations[rank].first ||
                          rotations[rank - 1].second != rotations[rank].second;
            next_classes[current] = next_classes[previous] + differs;
            previous = current;
        }
        int *temp = classes;
        classes = next_classes;
        next_classes = temp;
    }

    for (size_t rank = 0; rank < size; ++rank)
    {
        size_t start = rotations[rank].index;
        transformed[rank] = text[(start + size - 1) % size];
        if (start == 0) *primary_index = rank;
    }
    free(rotations);
    free(classes);
    free(next_classes);
    return transformed;
}

int main(void)
{
    size_t primary_index;
    char *result = burrows_wheeler_transform("banana", &primary_index);
    if (result == NULL) return 1;
    printf("%s %zu\n", result, primary_index);
    free(result);
    return 0;
}
