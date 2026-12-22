PATH = "../input"


def get_bcodes_from_input():
    with open(PATH, "r") as f:
        bcodes = f.read().splitlines()

    yield from bcodes


def get_len(barcode):
    for length in range(1, len(barcode) + 1):
        pattern = {}
        valid = True

        for i, col in enumerate(barcode):
            if col == "?":
                continue

            idx_pattern = i % length

            if idx_pattern not in pattern:
                pattern[idx_pattern] = col
            else:
                if pattern[idx_pattern] != col:
                    valid = False
                    break

        if valid:
            return length

    return 0


def get_combined_barcode():
    with open(PATH, "r") as f:
        content = f.read()

    full_barcode = content.replace("\n", "")

    return full_barcode


print(sum(get_len(bcode) for bcode in get_bcodes_from_input()))
print(get_len(get_combined_barcode()))
