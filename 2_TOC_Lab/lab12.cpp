// Lab 12: Turing Machine for L = { a^n b^n c^n | n >= 1 }
// Marks a->X, matching b->Y, matching c->Z, repeats until nothing left to mark.
#include <iostream>
#include <string>
using namespace std;

void printTape(char tape[], int len, int head)
{
    for (int i = 0; i < len; i++)
    {
        if (i == head)
            cout << ">" << tape[i] << "<";
        else
            cout << tape[i];
    }
}

bool simulateTM(string input, bool verbose)
{
    if (input.length() == 0)
    {
        if (verbose)
            cout << "  REJECT: empty string not allowed (n >= 1 required)\n";
        return false;
    }

    char tape[100];
    int len = 0;
    tape[len++] = 'B';
    for (int i = 0; i < (int)input.length(); i++)
        tape[len++] = input[i];
    tape[len++] = 'B';

    int step = 0;
    if (verbose)
    {
        cout << "  Step " << step++ << ": ";
        printTape(tape, len, 1);
        cout << "\n";
    }

    // Pre-check: input must already be in block order a*b*c*
    char lastSeen = 0;
    for (int p = 1; p < len - 1; p++)
    {
        char c = tape[p];
        if (c != 'a' && c != 'b' && c != 'c')
        {
            if (verbose)
                cout << "  REJECT: invalid symbol\n";
            return false;
        }
        if ((c == 'a' && (lastSeen == 'b' || lastSeen == 'c')) || (c == 'b' && lastSeen == 'c'))
        {
            if (verbose)
                cout << "  REJECT: input not in a*b*c* order\n";
            return false;
        }
        lastSeen = c;
    }
    if (verbose)
        cout << "  Pre-scan OK: input is in a*b*c* order\n";

    while (true)
    {
        // find leftmost unmarked 'a' (skip past X, Y, Z from earlier rounds)
        int i = 1;
        while (i < len && (tape[i] == 'X' || tape[i] == 'Y' || tape[i] == 'Z'))
            i++;
        if (i < len && tape[i] == 'B')
            break; // nothing left to process

        if (tape[i] != 'a')
        {
            if (verbose)
                cout << "  REJECT: expected 'a' but found something else\n";
            return false;
        }
        tape[i] = 'X';
        if (verbose)
        {
            cout << "  Step " << step++ << " (mark a->X): ";
            printTape(tape, len, i);
            cout << "\n";
        }

        // find matching 'b'
        int j = i + 1;
        while (j < len && (tape[j] == 'a' || tape[j] == 'X' || tape[j] == 'Y'))
            j++;
        if (j >= len || tape[j] != 'b')
        {
            if (verbose)
                cout << "  REJECT: no matching 'b'\n";
            return false;
        }
        tape[j] = 'Y';
        if (verbose)
        {
            cout << "  Step " << step++ << " (mark b->Y): ";
            printTape(tape, len, j);
            cout << "\n";
        }

        // find matching 'c'
        int k = j + 1;
        while (k < len && (tape[k] == 'b' || tape[k] == 'Y' || tape[k] == 'Z'))
            k++;
        if (k >= len || tape[k] != 'c')
        {
            if (verbose)
                cout << "  REJECT: no matching 'c'\n";
            return false;
        }
        tape[k] = 'Z';
        if (verbose)
        {
            cout << "  Step " << step++ << " (mark c->Z): ";
            printTape(tape, len, k);
            cout << "\n";
        }
    }

    // check nothing is left unmarked
    for (int i = 1; i < len - 1; i++)
    {
        if (tape[i] == 'a' || tape[i] == 'b' || tape[i] == 'c')
        {
            if (verbose)
                cout << "  REJECT: leftover unmatched symbol\n";
            return false;
        }
    }

    if (verbose)
    {
        cout << "  Halt & ACCEPT. Final tape: ";
        printTape(tape, len, -1);
        cout << "\n";
    }
    return true;
}

int main()
{
    cout << "=== Lab 12: Turing Machine for a^n b^n c^n ===\n\n";

    string tests[] = {"abc", "aabbcc", "aaabbbccc", "aabbbcc", "aabbc", "abcabc"};
    for (int t = 0; t < 6; t++)
    {
        cout << "Input: " << tests[t] << "\n";
        bool ok = simulateTM(tests[t], true);
        cout << "  Result: " << (ok ? "ACCEPTED" : "REJECTED") << "\n\n";
    }

    cout << "Enter a string over {a,b,c} (or 'exit'): ";
    string input;
    while (cin >> input && input != "exit")
    {
        bool ok = simulateTM(input, false);
        cout << (ok ? "ACCEPTED" : "REJECTED") << "\n";
        cout << "Enter a string over {a,b,c} (or 'exit'): ";
    }
    return 0;
}