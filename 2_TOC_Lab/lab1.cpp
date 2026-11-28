// Lab 1: DFA for strings over {a,b} that end with "ab"
// States: 0 = q0 (start), 1 = q1, 2 = q2 (final)
#include <iostream>
#include <string>
using namespace std;

int main()
{
    string tests[] = {"ab", "aaab", "ababa", "bba", "aabab", "b", "aab"};
    int totalTests = 7;

    for (int t = 0; t < totalTests; t++)
    {
        string w = tests[t];
        int state = 0; // start at q0

        cout << "Input: " << w << "\n";
        cout << "Start at q0";

        for (int i = 0; i < (int)w.length(); i++)
        {
            char c = w[i];
            int nextState;

            if (state == 0)
            {
                if (c == 'a')
                    nextState = 1;
                else
                    nextState = 0;
            }
            else if (state == 1)
            {
                if (c == 'a')
                    nextState = 1;
                else
                    nextState = 2;
            }
            else
            { // state == 2
                if (c == 'a')
                    nextState = 1;
                else
                    nextState = 0;
            }

            cout << " --" << c << "--> q" << nextState;
            state = nextState;
        }
        cout << "\n";

        if (state == 2)
            cout << "Result: ACCEPTED\n\n";
        else
            cout << "Result: REJECTED\n\n";
    }

    // Interactive part
    cout << "Enter your own strings (type exit to stop):\n";
    string input;
    while (cin >> input)
    {
        if (input == "exit")
            break;

        int state = 0;
        for (int i = 0; i < (int)input.length(); i++)
        {
            char c = input[i];
            if (state == 0)
                state = (c == 'a') ? 1 : 0;
            else if (state == 1)
                state = (c == 'a') ? 1 : 2;
            else
                state = (c == 'a') ? 1 : 0;
        }

        if (state == 2)
            cout << "ACCEPTED\n";
        else
            cout << "REJECTED\n";
    }

    return 0;
}