def burrows_wheeler_transform(text: str) -> tuple[str, int]:
    """Return the cyclic BWT last column and the row for the original text."""
    size = len(text)
    if size == 0:
        return "", 0

    order = sorted(range(size), key=lambda index: text[index])
    classes = [0] * size
    for rank in range(1, size):
        previous, current = order[rank - 1], order[rank]
        classes[current] = classes[previous] + (text[previous] != text[current])

    length = 1
    while length < size:
        order = sorted(
            range(size),
            key=lambda index: (classes[index], classes[(index + length) % size]),
        )
        next_classes = [0] * size
        for rank in range(1, size):
            previous, current = order[rank - 1], order[rank]
            previous_pair = (classes[previous], classes[(previous + length) % size])
            current_pair = (classes[current], classes[(current + length) % size])
            next_classes[current] = next_classes[previous] + (previous_pair != current_pair)
        classes = next_classes
        length *= 2

    primary_index = order.index(0)
    return "".join(text[(index - 1) % size] for index in order), primary_index


if __name__ == "__main__":
    print(burrows_wheeler_transform("banana"))
