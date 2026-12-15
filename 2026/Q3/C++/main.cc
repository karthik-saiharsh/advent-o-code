#include <bits/stdc++.h>

using namespace std;

#define INPUT "../input"

vector<vector<char>> matrix;
int n;
vector<pair<int, int>> hashes;
using Point = pair<int, int>;
using Square = tuple<Point, Point, Point, Point>;
set<Square> seen_squares;

void populate_matrix();
bool check_grid_square(int i, int j, int kernel_size);
int do_pass(int kernel_size);
void get_all_hashes();
int check_rotated_square(Point p1, Point p2);
bool validate_square_bounds(Point p1, Point p2, Point p3, Point p4);
bool validate_bounds_for_point(Point p);
bool verify_square_rotated(Point p1, Point p2, Point p3, Point p4);

int main()
{
    populate_matrix();

    // Part 1 solution
    int squares = 0;
    for (int i = 1; i < n; i++)
    {
        squares += do_pass(i);
    }
    cout << squares << endl;

    // Part 2 solution
    get_all_hashes();

    squares = 0;

    for (Point p1 : hashes)
    {
        for (Point p2 : hashes)
        {
            if (p1 != p2)
            {
                squares += check_rotated_square(p1, p2);
            }
        }
    }

    cout << squares << endl;

    return 0;
}

void populate_matrix()
{
    ifstream file(INPUT);

    if (!file.is_open())
    {
        cerr << "Could not open input file" << endl;
        exit(EXIT_FAILURE);
    }

    string line;
    while (getline(file, line))
    {
        vector<char> row;
        for (char c : line)
        {
            if (c != '\n')
                row.push_back(c);
        }
        matrix.push_back(row);
    }

    // Set size of matrix
    n = matrix.size();
}

int do_pass(int kernel_size)
{
    int squares = 0;
    int i = 0;

    while (i + kernel_size < n)
    {
        int j = 0;
        while (j + kernel_size < n)
        {
            if (check_grid_square(i, j, kernel_size))
                squares++;
            j++;
        }
        i++;
    }

    return squares;
}

bool check_grid_square(int i, int j, int kernel_size)
{
    if (i + kernel_size < n && j + kernel_size < n)
    {
        char tl = matrix[i][j];
        char tr = matrix[i][j + kernel_size];
        char bl = matrix[i + kernel_size][j];
        char br = matrix[i + kernel_size][j + kernel_size];

        if (tl == '#' && tr == '#' && bl == '#' && br == '#')
            return true;
    }
    return false;
}

void get_all_hashes()
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (matrix[i][j] == '#')
            {
                hashes.push_back({i, j});
            }
        }
    }
}

int check_rotated_square(Point p1, Point p2)
{
    int x1 = p1.first;
    int y1 = p1.second;

    int x2 = p2.first;
    int y2 = p2.second;

    Point vec = {x2 - x1, y2 - y1};

    int squares = 0;

    Point clockwise_rot = {-vec.second, vec.first};
    Point anti_clockwise_rot = {vec.second, -vec.first};

    // Two squares are possible, check the first one
    int x3 = x1 + clockwise_rot.first, y3 = y1 + clockwise_rot.second;
    int x4 = x2 + clockwise_rot.first, y4 = y2 + clockwise_rot.second;
    if (verify_square_rotated({x1, y1}, {x2, y2}, {x3, y3}, {x4, y4}))
        squares++;

    // Check the second square
    x3 = x1 + anti_clockwise_rot.first, y3 = y1 + anti_clockwise_rot.second;
    x4 = x2 + anti_clockwise_rot.first, y4 = y2 + anti_clockwise_rot.second;
    if (verify_square_rotated({x1, y1}, {x2, y2}, {x3, y3}, {x4, y4}))
        squares++;

    return squares;
}

bool validate_square_bounds(Point p1, Point p2, Point p3, Point p4)
{
    return validate_bounds_for_point(p1) &&
           validate_bounds_for_point(p2) &&
           validate_bounds_for_point(p3) &&
           validate_bounds_for_point(p4);
}

bool validate_bounds_for_point(Point p)
{
    return p.first >= 0 && p.first < n &&
           p.second >= 0 && p.second < n;
}

bool verify_square_rotated(Point p1, Point p2, Point p3, Point p4)
{
    if (validate_square_bounds(p1, p2, p3, p4))
    {
        // Check if p3, p4 have a hash
        if(matrix[p3.first][p3.second] != '#' || matrix[p4.first][p4.second] != '#') return false;

        vector<Point> sq = {p1, p2, p3, p4};
        sort(sq.begin(), sq.end());

        Square sq_t(sq[0], sq[1], sq[2], sq[3]);

        if (seen_squares.count(sq_t))
            return false;

        seen_squares.insert(sq_t);
        return true;
    }
    return false;
}