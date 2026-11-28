// Lab 4: Mealy and Moore Machine for 2's Complement Generator
// Rule: scan bits from right (LSB) to left (MSB).
// Copy bits unchanged until the first 1 is found (keep that 1 unchanged),
// then flip every bit after that.
#include <iostream>
#include <string>
using namespace std;

string mealy2sComplement(string bin)
{
    // reverse so we process LSB first
    string rev = "";
    for (int i = (int)bin.length() - 1; i >= 0; i--)
        rev += bin[i];

    string outRev = "";
    int state = 0; // 0 = copy mode, 1 = complement mode

    for (int i = 0; i < (int)rev.length(); i++)
    {
        char bit = rev[i];
        char outBit;

        if (state == 0)
        {
            if (bit == '0')
            {
                outBit = '0';
            }
            else
            {
                outBit = '1';
                state = 1;
            } // first 1 found, switch mode
        }
        else
        {
            outBit = (bit == '0') ? '1' : '0';
        }
        outRev += outBit;
    }

    // reverse back to normal order
    string result = "";
    for (int i = (int)outRev.length() - 1; i >= 0; i--)
        result += outRev[i];
    return result;
}

int main()
{
    cout << "=== Lab 4: Mealy/Moore Machine - 2's Complement ===\n\n";

    string tests[] = {"1100", "1010", "1000", "0110", "11111"};
    int totalTests = 5;

    for (int t = 0; t < totalTests; t++)
    {
        string bin = tests[t];
        string result = mealy2sComplement(bin);
        cout << "Input:  " << bin << "\n";
        cout << "Output: " << result << "\n";
        cout << "(Moore machine gives the same output but needs one extra\n";
        cout << " dummy state at the very start before real output begins.)\n\n";
    }

    cout << "Enter a binary string (or 'exit'): ";
    string input;
    while (cin >> input && input != "exit")
    {
        bool valid = true;
        for (int i = 0; i < (int)input.length(); i++)
            if (input[i] != '0' && input[i] != '1')
                valid = false;

        if (!valid)
            cout << "Invalid binary string.\n";
        else
            cout << "2's Complement: " << mealy2sComplement(input) << "\n";

        cout << "Enter a binary string (or 'exit'): ";
    }
    return 0;
}