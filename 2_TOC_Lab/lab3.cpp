// Lab 3: Epsilon-Closure computation and epsilon-NFA to DFA conversion
// States: q0,q1,q2,q3 ; alphabet {a,b} ; epsilon shown as symbol index 2
//   delta(q0,eps) = q1
//   delta(q1,a)   = q1
//   delta(q1,eps) = q2
//   delta(q2,b)   = q2
//   delta(q2,eps) = q3
#include <iostream>
using namespace std;

int numStates = 4;
// trans[state][symbol] : symbol 0='a', 1='b', 2=epsilon ; value -1 means no transition
int trans[4][3] = {
    {-1, -1, 1}, // q0
    {1, -1, 2},  // q1
    {-1, 2, 3},  // q2
    {-1, -1, -1} // q3
};

void epsClosure(int state, bool result[4])
{
    result[state] = true;
    int eps = trans[state][2];
    if (eps != -1 && !result[eps])
    {
        cout << "    eps-edge q" << state << " -> q" << eps << "\n";
        epsClosure(eps, result);
    }
}

void printSet(bool s[4])
{
    cout << "{";
    bool first = true;
    for (int i = 0; i < 4; i++)
    {
        if (s[i])
        {
            if (!first)
                cout << ",";
            cout << "q" << i;
            first = false;
        }
    }
    cout << "}";
}

int main()
{
    cout << "=== Lab 3: Epsilon-Closure and eps-NFA to DFA ===\n\n";

    cout << "Step 1: Epsilon-closures of each state\n";
    bool closures[4][4] = {false};
    for (int s = 0; s < 4; s++)
    {
        cout << "  eps-closure(q" << s << "):\n";
        epsClosure(s, closures[s]);
        cout << "    Result = ";
        printSet(closures[s]);
        cout << "\n";
    }

    cout << "\nStep 2: Build equivalent DFA using eps-closures\n";
    bool dfaStates[10][4];
    int dfaCount = 1;
    for (int i = 0; i < 4; i++)
        dfaStates[0][i] = closures[0][i]; // start = eps-closure(q0)

    int dfaTrans[10][2];

    for (int cur = 0; cur < dfaCount; cur++)
    {
        for (int sym = 0; sym < 2; sym++)
        { // 0=a, 1=b
            bool moved[4] = {false, false, false, false};
            for (int s = 0; s < 4; s++)
            {
                if (dfaStates[cur][s])
                {
                    int dest = trans[s][sym];
                    if (dest != -1)
                    {
                        for (int k = 0; k < 4; k++)
                            if (closures[dest][k])
                                moved[k] = true;
                    }
                }
            }

            int foundIndex = -1;
            for (int k = 0; k < dfaCount; k++)
            {
                bool same = true;
                for (int s = 0; s < 4; s++)
                    if (dfaStates[k][s] != moved[s])
                        same = false;
                if (same)
                {
                    foundIndex = k;
                    break;
                }
            }
            if (foundIndex == -1)
            {
                for (int s = 0; s < 4; s++)
                    dfaStates[dfaCount][s] = moved[s];
                foundIndex = dfaCount;
                dfaCount++;
            }
            dfaTrans[cur][sym] = foundIndex;
        }
    }

    cout << "\nFinal DFA transition matrix:\n";
    cout << "State\ta\tb\tFinal?\n";
    for (int i = 0; i < dfaCount; i++)
    {
        bool isFinal = dfaStates[i][3]; // q3 is the only final state
        cout << "S" << i << "\tS" << dfaTrans[i][0] << "\tS" << dfaTrans[i][1]
             << "\t" << (isFinal ? "YES" : "no") << "\n";
    }
    cout << "\nStart state: S0\n";

    return 0;
}