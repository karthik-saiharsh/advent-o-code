#include <bits/stdc++.h>

#define PATH "../input"

using namespace std;

vector<int> nums; // Numbers from the input

// Define 2 vectors for most and least frequent number triplets
vector<int> top;
vector<int> bottom;

// Define a map to keep track of counts
unordered_map<int, int> counts;

// functions
int loadData();
void get_min_max(int &min, int &max);

int main()
{
    // Load data into vector
    if (loadData() != 0)
        return 1;

    for (int num : nums)
    {
        if (counts.find(num) != counts.end())
        {
            counts[num]++;
        }
        else
        {
            counts[num] = 1;
        }
    }

    for (const auto [num, _] : counts)
    {
        // After counts are set, update the top and bottom
        if (top.size() < 3)
        {
            top.push_back(num);
            bottom.push_back(num);
        }
        else
        {
            int min = 0, max = 0;
            get_min_max(min, max);

            if (counts[num] > counts[top[min]])
                top[min] = num;
            if (counts[num] < counts[bottom[max]])
                bottom[max] = num;
        }
    }

    // Print the Product of most and least frequent elements
    cout << "Top most frequent: " << top[0] * top[1] * top[2] << endl;
    cout << "Least most frequent: " << bottom[0] * bottom[1] * bottom[2] << endl;

    return 0;
}

int loadData()
{
    ifstream in(PATH);

    if (!in.is_open())
    {
        cout << "Failed to open input" << endl;
        return 1;
    }

    string line;
    while (getline(in, line))
    {
        if (line.size())
        {
            int num = stoi(line);
            nums.push_back(num);
        }
    }

    return 0;
}

void get_min_max(int &min, int &max)
{
    // sets the index of the least frequent item from the top three
    // and the most frequent from the bottom three.
    int min_idx = 0;
    int max_idx = 0;

    for (int i = 0; i < 3; i++)
    {
        if (counts[top[i]] < counts[top[min_idx]])
            min_idx = i;
        if (counts[bottom[i]] > counts[bottom[max_idx]])
            max_idx = i;
    }

    min = min_idx;
    max = max_idx;
}