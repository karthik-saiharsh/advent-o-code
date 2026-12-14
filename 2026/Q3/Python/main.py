class Solution:
    def __init__(self):
        self.data = None
        self.matrix = []
        self.n = None
        self.hash_coords = []
        self.squares_seen = set()

    def load_data(self):
        with open("../input", "r") as f:
            src = f.read().splitlines()

        for line in src:
            row = [c for c in line.strip()]
            self.matrix.append(row)

        self.n = len(self.matrix)

    def do_pass(self, kernel_size):
        i = 0
        squares = 0

        while i < self.n:
            j = 0
            while j < self.n:
                if self.check_square(i, j, kernel_size):
                    squares += 1
                j += 1
            i += 1

        return squares

    def check_square(self, i, j, kernel_size):
        if (
            i < self.n
            and j < self.n
            and i + kernel_size < self.n
            and j + kernel_size < self.n
        ):
            tl = self.matrix[i][j]
            tr = self.matrix[i][j + kernel_size]
            bl = self.matrix[i + kernel_size][j]
            br = self.matrix[i + kernel_size][j + kernel_size]
            # print(tr, tl, bl, br, "\n")
            if tl == "#" and tr == "#" and bl == "#" and br == "#":
                return True
        return False

    def enumerate_hashes(self):
        for i in range(self.n):
            for j in range(self.n):
                if self.matrix[i][j] == "#":
                    self.hash_coords.append((i, j))

    def get_hash_pair(self):
        for i in range(len(self.hash_coords)):
            for j in range(i + 1, len(self.hash_coords)):
                yield self.hash_coords[i], self.hash_coords[j]

    def get_squares(self, s1, s2):
        x1, y1 = s1
        x2, y2 = s2
        dir_vector = (x2 - x1, y2 - y1)
        clock_wise_rot = (-dir_vector[1], dir_vector[0])
        anti_clock_wise_rot = (dir_vector[1], -dir_vector[0])

        squares = 0

        # Check for clockwise rotation
        x3, y3 = (x1 + clock_wise_rot[0], y1 + clock_wise_rot[1])
        x4, y4 = (x2 + clock_wise_rot[0], y2 + clock_wise_rot[1])

        if (
            x3 >= 0
            and y3 >= 0
            and x4 >= 0
            and y4 >= 0
            and x3 < self.n
            and y3 < self.n
            and x4 < self.n
            and y4 < self.n
            and self.matrix[x3][y3] == "#"
            and self.matrix[x4][y4] == "#"
            and self.check_if_unique(((x1, y1), (x2, y2), (x3, y3), (x4, y4)))
        ):
            squares += 1
            self.add_square_to_seen(((x1, y1), (x2, y2), (x3, y3), (x4, y4)))

        # Check for anti clock wise rotation
        x3, y3 = (x1 + anti_clock_wise_rot[0], y1 + anti_clock_wise_rot[1])
        x4, y4 = (x2 + anti_clock_wise_rot[0], y2 + anti_clock_wise_rot[1])

        if (
            x3 >= 0
            and y3 >= 0
            and x4 >= 0
            and y4 >= 0
            and x3 < self.n
            and y3 < self.n
            and x4 < self.n
            and y4 < self.n
            and self.matrix[x3][y3] == "#"
            and self.matrix[x4][y4] == "#"
            and self.check_if_unique(((x1, y1), (x2, y2), (x3, y3), (x4, y4)))
        ):
            squares += 1
            self.add_square_to_seen(((x1, y1), (x2, y2), (x3, y3), (x4, y4)))

        return squares

    def check_if_unique(self, coords):
        p1, p2, p3, p4 = coords
        sorted_coords = sorted([p1, p2, p3, p4])
        return tuple(sorted_coords) not in self.squares_seen

    def add_square_to_seen(self, coords):
        p1, p2, p3, p4 = coords
        sorted_coords = sorted([p1, p2, p3, p4])
        self.squares_seen.add(tuple(sorted_coords))


ans = Solution()
ans.load_data()

# Part 1 Solution
# total_squares = 0
# for i in range(1, ans.n):
#     total_squares += ans.do_pass(i)
# print(total_squares)


# Part 2 Solution
total_squares = 0
ans.enumerate_hashes()
for p1, p2 in ans.get_hash_pair():
    total_squares += ans.get_squares(p1, p2)
print(total_squares)
