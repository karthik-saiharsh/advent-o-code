WAYPOINTS = "roygbv"

with open("../input", "r") as f:
    program = f.read().strip()


dist = 0
k = 0

# Part 1 
for inst in program:
    k = (k + 1) % len(WAYPOINTS)
    dist += 1

    while WAYPOINTS[k] != inst:
        k = (k + 1) % len(WAYPOINTS)
        dist += 1

print(dist)

# Part 2
WAYPOINTS_DESC = "rvbgyo"
counts = {}

# Count how many times each color appears in the program
for i in program:
    if i in counts:
        counts[i] += 1
    else:
        counts[i] = 1

# Helper function to get distance between two colors:
def get_dist(fr, to):
    idx = WAYPOINTS.find(fr)
    dist = 1
    idx = (idx + 1) % len(WAYPOINTS)

    while WAYPOINTS[idx] != to:
        dist += 1
        idx = (idx + 1) % len(WAYPOINTS)

    return dist


# Build the maximum distance a new
dist = 0
curr = 'r'

for col in WAYPOINTS_DESC:
    if col in counts != 0:
        freq = counts[col]
        dist += get_dist(curr, col)
        dist += (6 * (freq-1))
        curr = col

print(dist)