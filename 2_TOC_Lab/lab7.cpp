// Lab 7: CFG Derivation Tracer (Leftmost and Rightmost Derivation)
// Grammar:  S -> aSb | aAb        A -> cA | c
#include <iostream>
#include <string>
using namespace std;

string steps[50]; // stores each step of the derivation
int stepCount;
string target;

int findLeftmostNonTerminal(string form)
{
    for (int i = 0; i < (int)form.length(); i++)
        if (form[i] == 'S' || form[i] == 'A')
            return i;
    return -1;
}

int findRightmostNonTerminal(string form)
{
    for (int i = (int)form.length() - 1; i >= 0; i--)
        if (form[i] == 'S' || form[i] == 'A')
            return i;
    return -1;
}

// tries every production for the chosen non-terminal, backtracks on failure
bool derive(string form, bool leftmost)
{
    steps[stepCount] = form;
    stepCount++;

    int idx = leftmost ? findLeftmostNonTerminal(form) : findRightmostNonTerminal(form);

    if (idx == -1)
    {
        if (form == target)
            return true;
        stepCount--; // undo this failed branch
        return false;
    }

    char nt = form[idx];
    string options[2];
    if (nt == 'S')
    {
        options[0] = "aSb";
        options[1] = "aAb";
    }
    else
    {
        options[0] = "cA";
        options[1] = "c";
    }

    for (int i = 0; i < 2; i++)
    {
        string next = form.substr(0, idx) + options[i] + form.substr(idx + 1);
        if ((int)next.length() > (int)target.length() + 3)
            continue; // safety bound
        if (derive(next, leftmost))
            return true;
    }

    stepCount--; // undo, none of the options worked
    return false;
}

void printSteps()
{
    for (int i = 0; i < stepCount; i++)
    {
        cout << steps[i];
        if (i + 1 < stepCount)
            cout << " => ";
    }
    cout << "\n";
}

int main()
{
    cout << "=== Lab 7: CFG Derivation Tracer (LMD & RMD) ===\n\n";
    cout << "Grammar:\n  S -> aSb | aAb\n  A -> cA | c\n\n";

    string tests[] = {"aacbb", "acb", "aaccbb", "abb", "aab"};

    for (int t = 0; t < 5; t++)
    {
        target = tests[t];
        cout << "Target string: " << target << "\n";

        stepCount = 0;
        bool okLeft = derive("S", true);
        string lmdSteps[50];
        int lmdCount = stepCount;
        for (int i = 0; i < lmdCount; i++)
            lmdSteps[i] = steps[i];

        stepCount = 0;
        bool okRight = derive("S", false);

        if (!okLeft || !okRight)
        {
            cout << "  SYNTAX REJECTION: cannot be derived from the grammar.\n\n";
            continue;
        }

        cout << "  Leftmost Derivation:  ";
        for (int i = 0; i < lmdCount; i++)
        {
            cout << lmdSteps[i];
            if (i + 1 < lmdCount)
                cout << " => ";
        }
        cout << "\n";

        cout << "  Rightmost Derivation: ";
        printSteps();
        cout << "\n";
    }

    return 0;
}