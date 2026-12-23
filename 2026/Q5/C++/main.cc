#include <bits/stdc++.h>

using namespace std;

#define PATH "../input"

vector<string> get_instructions();
int process_instruction_set(vector<string> &instructions);
int part1(vector<string> &instructions);
int part2(vector<string> &instructions);

int main()
{
    vector<string> instructions = get_instructions();

    cout << part1(instructions) << endl;
    cout << part2(instructions) << endl;

    return 0;
}

vector<string> get_instructions()
{
    vector<string> instructions;

    fstream file(PATH);

    if (!file.is_open())
    {
        cout << "Couldn't open input file" << endl;
        exit(1);
    }

    string line;
    getline(file, line);

    string inst;
    for (char c : line)
    {
        if (c == ' ')
        {
            instructions.push_back(inst);
            inst = "";
        }
        else
        {
            inst += c;
        }
    }
    instructions.push_back(inst);

    return instructions;
}

int process_instruction_set(vector<string> &instructions)
{
    int result = 0;

    for (string inst : instructions)
    {
        string de_bracketed = inst.substr(1, inst.size() - 2);

        if (de_bracketed[0] == '*')
        {
            string n2 = de_bracketed.substr(1);
            int num = stoi(n2);
            result *= num;
        }
        else if (de_bracketed[0] == '/')
        {
            string n2 = de_bracketed.substr(1);
            int num = stoi(n2);
            result /= num;
        }
        else if (de_bracketed[0] == 'b')
        {
            result /= 10;
        }
        else if (de_bracketed[0] == 'o')
        {
            stringstream ss;
            ss << oct << result;
            string oct_as_dec = ss.str();
            result = stoi(oct_as_dec);
        }
        else if (de_bracketed.find("->") != string::npos)
        {
            size_t pos = de_bracketed.find("->");
            string before = de_bracketed.substr(0, pos);
            string after = de_bracketed.substr(pos + 2);

            string new_result = "";
            string curr_result = to_string(result);

            for (char c : curr_result)
            {
                if (c == before[0])
                {
                    new_result += after;
                }
                else
                {
                    new_result += c;
                }
            }

            result = stoi(new_result);
        }
        else
        {
            int num = stoi(de_bracketed);
            result = (result * 10) + num;
        }
    }

    return result;
}

int part1(vector<string> &instructions)
{
    // Get all possible three sized instruction sets
    vector<vector<string>> possible_instructions;

    for (string first : instructions)
    {
        vector<string> f = {first};
        possible_instructions.push_back(f);

        for (string second : instructions)
        {
            vector<string> s = {first, second};
            possible_instructions.push_back(s);

            for (string third : instructions)
            {
                vector<string> t = {first, second, third};
                possible_instructions.push_back(t);
            }
        }
    }

    // Get the unique reachable numbers
    unordered_set<int> results;
    for (vector<string> ins : possible_instructions)
    {
        results.insert(process_instruction_set(ins));
    }

    // Return final result
    int sum = 0;
    for (int n : results)
    {
        sum += n;
    }

    return sum;
}

int part2(vector<string> &instructions)
{
    unordered_set<int> visited;
    queue<int> q;
    q.push(0);

    // Start bfs
    while (!q.empty())
    {
        int curr = q.front();
        q.pop();

        if (visited.count(curr) == 0 && curr <= 9999)
        {
            visited.insert(curr);
            for (string i : instructions)
            {
                stringstream ss;
                ss << "[" << curr << "]";
                vector<string> instruction = {ss.str(), i};
                int result = process_instruction_set(instruction);
                q.push(result);
            }
        }
    }

    int sum = 0;
    for (int n : visited)
    {
        sum += n;
    }

    return sum;
}