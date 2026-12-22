#include <bits/stdc++.h>

using namespace std;

#define PATH "../input"

vector<string> get_barcodes();
int part1(vector<string> bcodes);
int get_len(string bcode);

int main()
{
    vector<string> bcodes = get_barcodes();

    cout << part1(bcodes) << endl;

    string full_bcode;
    for(string code : bcodes) full_bcode += code;

    cout << get_len(full_bcode) << endl;
}

vector<string> get_barcodes()
{
    vector<string> bcodes;

    // Open file
    fstream file(PATH);

    if (!file.is_open())
    {
        cout << "Failed to open input file" << endl;
        exit(1);
    }

    string line;
    while (getline(file, line))
    {
        bcodes.push_back(line);
    }

    return bcodes;
}

int part1(vector<string> bcodes)
{
    int sum = 0;

    for (string code : bcodes)
    {
        sum += get_len(code);
    }

    return sum;
}

int get_len(string bcode)
{
    for (int len = 1; len < bcode.size() + 1; len++)
    {
        unordered_map<int, char> pattern;
        bool valid = true;

        for (int i = 0; i < bcode.size(); i++)
        {
            char col = bcode[i];

            if(col == '?') continue;

            int idx_pattern = i % len;

            if (pattern.find(idx_pattern) != pattern.end())
            {
                if (pattern[idx_pattern] != col)
                {
                    valid = false;
                    break;
                }
            }
            else
            {
                pattern[idx_pattern] = col;
            }
        }

        if (valid)
        {
            return len;
        }
    }

    return 0;
}