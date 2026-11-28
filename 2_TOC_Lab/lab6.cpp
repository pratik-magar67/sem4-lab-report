// Lab 6: DFA Minimization using Table Filling Algorithm (Myhill-Nerode)
// States numbered 0..5 representing A,B,C,D,E,F
#include <iostream>
using namespace std;

int main()
{
    int n = 6;
    char names[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
    int delta[6][2] = {
        {1, 2}, // A: 0->B, 1->C
        {0, 3}, // B: 0->A, 1->D
        {4, 5}, // C: 0->E, 1->F
        {4, 5}, // D: 0->E, 1->F
        {4, 5}, // E: 0->E, 1->F
        {5, 5}  // F: 0->F, 1->F
    };
    bool isFinal[6] = {false, false, true, true, false, false}; // C, D are final
    int start = 0;                                              // A

    cout << "=== Lab 6: DFA Minimization (Table Filling) ===\n\n";
    cout << "Input DFA:\n";
    for (int i = 0; i < n; i++)
    {
        cout << "  " << names[i] << ": 0->" << names[delta[i][0]]
             << "  1->" << names[delta[i][1]]
             << (isFinal[i] ? "  [FINAL]" : "") << "\n";
    }

    bool marked[6][6] = {false};

    // Step 1: mark pairs where one is final and other is not
    cout << "\nStep 1: Mark final/non-final pairs\n";
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (isFinal[i] != isFinal[j])
            {
                marked[i][j] = marked[j][i] = true;
                cout << "  Mark (" << names[i] << "," << names[j] << ")\n";
            }
        }
    }

    // Step 2: repeatedly mark pairs whose transitions lead to marked pairs
    cout << "\nStep 2: Propagate marks\n";
    bool changed = true;
    while (changed)
    {
        changed = false;
        for (int i = 0; i < n; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                if (marked[i][j])
                    continue;
                for (int sym = 0; sym < 2; sym++)
                {
                    int ni = delta[i][sym];
                    int nj = delta[j][sym];
                    if (ni != nj && marked[ni][nj])
                    {
                        marked[i][j] = marked[j][i] = true;
                        changed = true;
                        cout << "  Mark (" << names[i] << "," << names[j]
                             << ") because (" << names[ni] << "," << names[nj] << ") is marked\n";
                        break;
                    }
                }
            }
        }
    }

    // Step 3: group unmarked (equivalent) states
    int group[6];
    for (int i = 0; i < n; i++)
        group[i] = -1;
    int groupCount = 0;
    for (int i = 0; i < n; i++)
    {
        if (group[i] != -1)
            continue;
        group[i] = groupCount;
        for (int j = i + 1; j < n; j++)
            if (!marked[i][j])
                group[j] = groupCount;
        groupCount++;
    }

    cout << "\nMinimized states:\n";
    for (int g = 0; g < groupCount; g++)
    {
        cout << "  {";
        bool first = true;
        for (int i = 0; i < n; i++)
        {
            if (group[i] == g)
            {
                if (!first)
                    cout << ",";
                cout << names[i];
                first = false;
            }
        }
        cout << "}\n";
    }

    cout << "\nMinimized DFA transition table:\n";
    cout << "State\t0\t1\tFinal?\n";
    bool reported[6] = {false};
    for (int i = 0; i < n; i++)
    {
        if (reported[group[i]])
            continue;
        reported[group[i]] = true;
        int t0 = group[delta[i][0]];
        int t1 = group[delta[i][1]];
        cout << "G" << group[i] << "\tG" << t0 << "\tG" << t1
             << "\t" << (isFinal[i] ? "YES" : "no") << "\n";
    }

    cout << "\nStart state group: G" << group[start] << "\n";
    cout << "Original states: " << n << "  Minimized states: " << groupCount << "\n";

    return 0;
}