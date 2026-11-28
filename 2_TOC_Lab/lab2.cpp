// Lab 2: Convert NFA to DFA using Subset Construction
// NFA: states q0,q1,q2 ; alphabet {0,1}
//   delta(q0,0) = {q0,q1}   delta(q0,1) = {q0}
//   delta(q1,1) = {q2}
//   delta(q2,*) = {}  (no outgoing transitions)
#include <iostream>
using namespace std;

int main()
{
    int numStates = 3;  // q0, q1, q2
    int finalState = 2; // q2

    // nfa[state][symbol][j] = 1 if there is a transition to state j on that symbol
    // symbol 0 means '0', symbol 1 means '1'
    bool nfa[3][2][3] = {0};
    nfa[0][0][0] = true;
    nfa[0][0][1] = true; // delta(q0,0) = {q0,q1}
    nfa[0][1][0] = true; // delta(q0,1) = {q0}
    nfa[1][1][2] = true; // delta(q1,1) = {q2}

    cout << "=== Lab 2: NFA to DFA (Subset Construction) ===\n\n";

    // Each DFA state is represented as a set of NFA states, stored as a boolean array of size 3
    bool dfaStates[10][3]; // up to 10 possible composite states
    int dfaCount = 0;

    // start state = {q0}
    dfaStates[0][0] = true;
    dfaStates[0][1] = false;
    dfaStates[0][2] = false;
    dfaCount = 1;

    int dfaTrans[10][2]; // dfaTrans[state][symbol] = index of next composite state

    for (int cur = 0; cur < dfaCount; cur++)
    {
        for (int sym = 0; sym < 2; sym++)
        {
            bool result[3] = {false, false, false};

            // union of NFA transitions for all states in this composite set
            for (int s = 0; s < numStates; s++)
            {
                if (dfaStates[cur][s])
                {
                    for (int j = 0; j < numStates; j++)
                    {
                        if (nfa[s][sym][j])
                            result[j] = true;
                    }
                }
            }

            // check if this result set already exists among dfaStates
            int foundIndex = -1;
            for (int k = 0; k < dfaCount; k++)
            {
                bool same = true;
                for (int s = 0; s < numStates; s++)
                    if (dfaStates[k][s] != result[s])
                        same = false;
                if (same)
                {
                    foundIndex = k;
                    break;
                }
            }

            if (foundIndex == -1)
            {
                // add as a new composite state
                for (int s = 0; s < numStates; s++)
                    dfaStates[dfaCount][s] = result[s];
                foundIndex = dfaCount;
                dfaCount++;
            }

            dfaTrans[cur][sym] = foundIndex;
        }
    }

    // Print composite state names
    cout << "DFA States found:\n";
    for (int i = 0; i < dfaCount; i++)
    {
        cout << "  [";
        bool first = true;
        for (int s = 0; s < numStates; s++)
        {
            if (dfaStates[i][s])
            {
                if (!first)
                    cout << ",";
                cout << "q" << s;
                first = false;
            }
        }
        cout << "]";
        if (dfaStates[i][finalState])
            cout << "  <-- final state";
        cout << "\n";
    }

    cout << "\nDFA Transition Table:\n";
    cout << "State\t\t0\t\t1\n";
    for (int i = 0; i < dfaCount; i++)
    {
        cout << "S" << i << "\t\tS" << dfaTrans[i][0] << "\t\tS" << dfaTrans[i][1] << "\n";
    }

    cout << "\nStart state: S0\n";
    cout << "Final state(s): ";
    for (int i = 0; i < dfaCount; i++)
        if (dfaStates[i][finalState])
            cout << "S" << i << " ";
    cout << "\n";

    return 0;
}