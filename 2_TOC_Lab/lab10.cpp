// Lab 10: NPDA for L = { a^n b^n | n >= 1 }
// Uses a simple character array as the stack.
#include <iostream>
#include <string>
using namespace std;

void printStack(char stack[], int top)
{
    cout << "[";
    for (int i = 0; i <= top; i++)
        cout << stack[i];
    cout << "]";
}

bool simulateNPDA(string w, bool verbose)
{
    char stack[100];
    int top = 0;
    stack[0] = 'Z'; // Z0

    if (verbose)
    {
        cout << "  Stack: ";
        printStack(stack, top);
        cout << "\n";
    }

    int i = 0;
    int n = (int)w.length();

    // Phase 1: push A for every 'a'
    while (i < n && w[i] == 'a')
    {
        top++;
        stack[top] = 'A';
        if (verbose)
        {
            cout << "  Read a -> push A, Stack: ";
            printStack(stack, top);
            cout << "\n";
        }
        i++;
    }
    if (i == 0)
    {
        if (verbose)
            cout << "  REJECT: must start with 'a'\n";
        return false;
    }

    // Phase 2: pop A for every 'b'
    while (i < n && w[i] == 'b')
    {
        if (top == 0)
        {
            if (verbose)
                cout << "  REJECT: extra 'b' with no matching 'a'\n";
            return false;
        }
        top--;
        if (verbose)
        {
            cout << "  Read b -> pop A, Stack: ";
            printStack(stack, top);
            cout << "\n";
        }
        i++;
    }

    if (i != n)
    {
        if (verbose)
            cout << "  REJECT: wrong symbol order (all a's must come before all b's)\n";
        return false;
    }

    bool accepted = (top == 0); // stack back to just Z0
    if (verbose)
        cout << (accepted ? "  ACCEPT\n" : "  REJECT: unequal number of a's and b's\n");
    return accepted;
}

int main()
{
    cout << "=== Lab 10: NPDA for a^n b^n ===\n\n";

    string tests[] = {"ab", "aabb", "aaabbb", "aaabb", "aabbb", "aaa", "abab", "aaabbbb"};
    for (int t = 0; t < 8; t++)
    {
        cout << "Input: " << tests[t] << "\n";
        bool ok = simulateNPDA(tests[t], true);
        cout << "  Result: " << (ok ? "ACCEPTED" : "REJECTED") << "\n\n";
    }

    cout << "Enter a string over {a,b} (or 'exit'): ";
    string input;
    while (cin >> input && input != "exit")
    {
        bool ok = simulateNPDA(input, false);
        cout << (ok ? "ACCEPTED" : "REJECTED") << "\n";
        cout << "Enter a string over {a,b} (or 'exit'): ";
    }
    return 0;
}