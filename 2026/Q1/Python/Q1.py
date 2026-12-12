def get_min_max(counts, arr1, arr2):
    min_idx = 0
    max_idx = 0

    for i in range(len(arr1)):
        if counts[arr1[i]] < counts[arr1[min_idx]]:
            min_idx = i
        if counts[arr2[i]] > counts[arr2[max_idx]]:
            max_idx = i

    return min_idx, max_idx


ids = None

with open("Q1.i", "r") as f:
    data = f.read()
    ids = data.split("\n")

id_nums = [int(i) for i in ids[:-1]]  # Box IDs

# Get the count of each id
counts = {}
for i in id_nums:
    if not i in counts:
        counts[i] = 1
    else:
        counts[i] += 1

# Get the top three
top_three = []
bottom_three = []

for key in counts:
    if len(top_three) < 3:
        top_three.append(key)
        bottom_three.append(key)
    else:
        replacement_min, replacement_max = get_min_max(counts, top_three, bottom_three)
        if counts[key] > counts[top_three[replacement_min]]:
            top_three[replacement_min] = key

        if counts[key] < counts[bottom_three[replacement_max]]:
            bottom_three[replacement_max] = key

print(f"Product of Maximum repeated: {top_three[0] * top_three[1] * top_three[2] }")
print(
    f"Product of Minimum Repeated: {bottom_three[0] * bottom_three[1] * bottom_three[2] }"
)
