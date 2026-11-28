// Lab 11: Turing Machine for Unary Addition
// Tape input format: 1's + 1's, e.g. "111+11" means 3+2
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

string simulateTM(string input, bool verbose)
{
    char tape[100];
    int len = 0;
    tape[len++] = 'B'; // left blank
    for (int i = 0; i < (int)input.length(); i++)
        tape[len++] = input[i];
    tape[len++] = 'B'; // right blank

    int head = 1; // start at first real symbol
    int step = 0;
    if (verbose)
    {
        cout << "  Step " << step++ << ": ";
        printTape(tape, len, head);
        cout << "\n";
    }

    // Phase 1: move right until '+' found, replace with '1'
    while (tape[head] != '+')
    {
        if (tape[head] == 'B')
        {
            if (verbose)
                cout << "  ERROR: no '+' found in input\n";
            return "";
        }
        head++;
        if (verbose)
        {
            cout << "  Step " << step++ << ": ";
            printTape(tape, len, head);
            cout << "\n";
        }
    }
    tape[head] = '1'; // merge the two blocks
    if (verbose)
    {
        cout << "  Step " << step++ << " (overwrite + with 1): ";
        printTape(tape, len, head);
        cout << "\n";
    }

    // Phase 2: move right to the trailing blank
    while (tape[head] != 'B')
    {
        head++;
        if (verbose)
        {
            cout << "  Step " << step++ << ": ";
            printTape(tape, len, head);
            cout << "\n";
        }
    }
    head--;           // step back to the last '1'
    tape[head] = 'B'; // erase the extra 1 caused by the merge
    if (verbose)
    {
        cout << "  Step " << step++ << " (erase extra trailing 1): ";
        printTape(tape, len, head);
        cout << "\n";
    }

    string result = "";
    for (int i = 0; i < len; i++)
        if (tape[i] == '1')
            result += '1';

    if (verbose)
    {
        cout << "  Halt & Accept. Final tape: ";
        printTape(tape, len, -1);
        cout << "\n";
    }
    return result;
}

int main()
{
    cout << "=== Lab 11: Turing Machine - Unary Addition ===\n\n";

    string tests[] = {"111+11", "11+1", "1+1", "1111+111"};
    for (int t = 0; t < 4; t++)
    {
        cout << "Input tape: " << tests[t] << "\n";
        string result = simulateTM(tests[t], true);
        cout << "  Result (unary): " << result << "   [decimal: " << result.length() << "]\n\n";
    }

    cout << "Enter tape (format 1's+1's, or 'exit'): ";
    string input;
    while (cin >> input && input != "exit")
    {
        string result = simulateTM(input, false);
        cout << "Result: " << result << " (decimal " << result.length() << ")\n";
        cout << "Enter tape (format 1's+1's, or 'exit'): ";
    }
    return 0;
}