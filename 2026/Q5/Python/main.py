from collections import deque

PATH = "../input"


def get_available_instructions():
    with open(PATH, "r") as f:
        content = f.read()

    instructions = content.strip().split(" ")

    return instructions


def build_three_sets(instructions):
    three_sets = set()

    for first in instructions:
        three_sets.add((first,))
        for second in instructions:
            three_sets.add((first, second))
            for third in instructions:
                three_sets.add((first, second, third))

    return three_sets


def process_triplet(triplet):
    result = 0

    for i in triplet:
        de_bracketed = i[1:-1]

        if de_bracketed[0] == "*":
            result *= int(de_bracketed[1:])

        elif de_bracketed[0] == "/":
            result //= int(de_bracketed[1:])

        elif de_bracketed[0] == "b":
            result //= 10

        elif de_bracketed[0] == "o":
            result = int(f"{result:o}")

        elif "->" in de_bracketed:
            num1, num2 = de_bracketed.split("->")
            str_res = str(result)
            str_res = str_res.replace(num1, num2)
            result = int(str_res)

        else:
            result = (result * 10) + int(de_bracketed)

    return result


### PART - 1
instructions = get_available_instructions()
three_sets = build_three_sets(instructions)

results = set()
for triplet in three_sets:
    results.add(process_triplet(triplet))

final = sum(results)
print(final)

## PART - 2. Perform BFS on Search Space
visited = set()
queue = deque([0])

while len(queue) > 0:
    curr = queue.popleft()

    # Visit This element if not
    if curr not in visited and curr <= 9999:
        visited.add(curr)

        # Expand neighbours by creating possible buttons from current
        for i in instructions:
            change = process_triplet((f"[{curr}]", i))
            queue.append(change)

print(sum(visited))