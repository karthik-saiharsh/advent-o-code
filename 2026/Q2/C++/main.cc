#include <bits/stdc++.h>

using namespace std;

#define INPUT "../input"
#define WAYPOINTS "roygbv"
#define WAYPOINTS_DESC "rvbgyo"
#define WAYPOINT_SIZE 6

string get_program();
int part1(string program);
int part2(string program);
int get_dist(char from, char to);

int main()
{
    string program = get_program();
    int p1 = part1(program);
    int p2 = part2(program);

    cout << p1 << endl
         << p2 << endl;
}

int part1(string program)
{
    int dist = 0;
    int k = 0;

    for (char c : program)
    {
        if (c != '\n')
        {
            dist++;
            k = (k + 1) % WAYPOINT_SIZE;

            while (WAYPOINTS[k] != c)
            {
                dist++;
                k = (k + 1) % WAYPOINT_SIZE;
            }
        }
    }

    return dist;
}

int part2(string program)
{
    unordered_map<char, int> counts;

    // Count how mant times each color appears in the program
    for (char c : program)
    {
        if (c != '\n')
        {
            if (counts.count(c) == 0)
                counts[c] = 1;
            else
                counts[c]++;
        }
    }

    // Calculate distances for the rearranged program
    int dist = 0;
    char curr = 'r';

    for (char c : WAYPOINTS_DESC)
    {
        if (counts.count(c) > 0)
        {
            int freq = counts[c];
            dist += get_dist(curr, c);
            dist += (6 * (freq - 1));
            curr = c;
        }
    }

    return dist;
}

// Helper functions
string get_program()
{
    ifstream file(INPUT);

    if (!file.is_open())
    {
        cout << "Input file not open" << endl;
        exit(EXIT_FAILURE);
    }

    string line;
    getline(file, line);

    return line;
}

int get_dist(char from, char to)
{
    string wp = WAYPOINTS;
    int start = wp.find(from);

    int dist = 1;
    start = (start + 1) % WAYPOINT_SIZE;

    while (WAYPOINTS[start] != to)
    {
        dist++;
        start = (start + 1) % WAYPOINT_SIZE;
    }

    return dist;
}