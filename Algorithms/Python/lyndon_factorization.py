def lyndon_factorization(text: str) -> list[str]:
    factors: list[str] = []
    start = 0
    while start < len(text):
        scan = start + 1
        candidate = start
        while scan < len(text) and text[candidate] <= text[scan]:
            if text[candidate] < text[scan]:
                candidate = start
            else:
                candidate += 1
            scan += 1
        factor_length = scan - candidate
        while start <= candidate:
            factors.append(text[start : start + factor_length])
            start += factor_length
    return factors


if __name__ == "__main__":
    print(lyndon_factorization("banana"))
