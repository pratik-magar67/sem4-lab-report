// Lab 9: PDA Simulation for Balanced Parentheses
// Uses a simple character array as the stack, with 'top' as the stack pointer.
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

bool simulatePDA(string w, bool verbose)
{
    char stack[100];
    int top = 0;
    stack[0] = 'Z'; // bottom-of-stack marker Z0

    if (verbose)
    {
        cout << "  Stack: ";
        printStack(stack, top);
    }

    for (int i = 0; i < (int)w.length(); i++)
    {
        char c = w[i];
        if (c == '(')
        {
            top++;
            stack[top] = '(';
            if (verbose)
            {
                cout << " -> ";
                printStack(stack, top);
            }
        }
        else if (c == ')')
        {
            if (stack[top] == '(')
            {
                top--;
                if (verbose)
                {
                    cout << " -> ";
                    printStack(stack, top);
                }
            }
            else
            {
                if (verbose)
                    cout << " -> REJECT (no matching '(')\n";
                return false;
            }
        }
        else
        {
            if (verbose)
                cout << " -> REJECT (invalid symbol)\n";
            return false;
        }
    }

    bool accepted = (top == 0); // only Z0 remains
    if (verbose)
        cout << (accepted ? " -> ACCEPT" : " -> REJECT (stack not empty)") << "\n";
    return accepted;
}

int main()
{
    cout << "=== Lab 9: PDA - Balanced Parentheses ===\n\n";

    string tests[] = {"(())", "(()", "()()", "(()))", "((()))", ")(", "((("};
    for (int t = 0; t < 7; t++)
    {
        cout << "Input: " << tests[t] << "\n";
        bool ok = simulatePDA(tests[t], true);
        cout << "  Result: " << (ok ? "ACCEPTED" : "REJECTED") << "\n\n";
    }

    cout << "Enter a string of parentheses (or 'exit'): ";
    string input;
    while (cin >> input && input != "exit")
    {
        bool ok = simulatePDA(input, false);
        cout << (ok ? "ACCEPTED" : "REJECTED") << "\n";
        cout << "Enter a string of parentheses (or 'exit'): ";
    }
    return 0;
}