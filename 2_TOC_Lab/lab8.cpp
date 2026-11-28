// Lab 8: CFG Simplification and CNF Conversion
// Grammar (has a useless symbol D, an epsilon-production, and a unit-production):
//   S -> AB | a
//   A -> a | eps      (eps = empty string)
//   B -> b | C
//   C -> c
//   D -> dD           (useless: unreachable from S)
#include <iostream>
#include <string>
using namespace std;

// A grammar rule is stored as (left-hand side character, right-hand side string)
char lhs[50];
string rhs[50];
int ruleCount;

void addRule(char l, string r)
{
    lhs[ruleCount] = l;
    rhs[ruleCount] = r;
    ruleCount++;
}

bool isNonTerminal(char c) { return c >= 'A' && c <= 'Z'; }

void printGrammar(string title)
{
    cout << title << ":\n";
    char printed[50];
    int printedCount = 0;

    for (int i = 0; i < ruleCount; i++)
    {
        bool already = false;
        for (int k = 0; k < printedCount; k++)
            if (printed[k] == lhs[i])
                already = true;
        if (already)
            continue;
        printed[printedCount++] = lhs[i];

        cout << "  " << lhs[i] << " -> ";
        bool first = true;
        for (int j = 0; j < ruleCount; j++)
        {
            if (lhs[j] == lhs[i])
            {
                if (!first)
                    cout << " | ";
                cout << rhs[j];
                first = false;
            }
        }
        cout << "\n";
    }
    cout << "\n";
}

int main()
{
    cout << "=== Lab 8: CFG Simplification and CNF Conversion ===\n\n";

    ruleCount = 0;
    addRule('S', "AB");
    addRule('S', "a");
    addRule('A', "a");
    addRule('A', "eps");
    addRule('B', "b");
    addRule('B', "C");
    addRule('C', "c");
    addRule('D', "dD"); // useless

    printGrammar("Original Grammar");

    char startSymbol = 'S';

    // ---- Step 1a: find generating non-terminals ----
    bool generating[26] = {false}; // index by letter - 'A'
    bool changed = true;
    while (changed)
    {
        changed = false;
        for (int i = 0; i < ruleCount; i++)
        {
            bool ok = (rhs[i] == "eps");
            if (!ok)
            {
                ok = true;
                for (int c = 0; c < (int)rhs[i].length(); c++)
                    if (isNonTerminal(rhs[i][c]) && !generating[rhs[i][c] - 'A'])
                        ok = false;
            }
            if (ok && !generating[lhs[i] - 'A'])
            {
                generating[lhs[i] - 'A'] = true;
                changed = true;
            }
        }
    }
    cout << "Generating non-terminals: ";
    for (int c = 0; c < 26; c++)
        if (generating[c])
            cout << (char)('A' + c) << " ";
    cout << "\n";

    // keep only rules where LHS is generating and RHS symbols are all generating
    char lhs2[50];
    string rhs2[50];
    int ruleCount2 = 0;
    for (int i = 0; i < ruleCount; i++)
    {
        if (!generating[lhs[i] - 'A'])
            continue;
        bool rhsOk = (rhs[i] == "eps");
        if (!rhsOk)
        {
            rhsOk = true;
            for (int c = 0; c < (int)rhs[i].length(); c++)
                if (isNonTerminal(rhs[i][c]) && !generating[rhs[i][c] - 'A'])
                    rhsOk = false;
        }
        if (rhsOk)
        {
            lhs2[ruleCount2] = lhs[i];
            rhs2[ruleCount2] = rhs[i];
            ruleCount2++;
        }
    }

    // ---- Step 1b: find reachable non-terminals from S ----
    bool reachable[26] = {false};
    reachable[startSymbol - 'A'] = true;
    changed = true;
    while (changed)
    {
        changed = false;
        for (int i = 0; i < ruleCount2; i++)
        {
            if (!reachable[lhs2[i] - 'A'])
                continue;
            for (int c = 0; c < (int)rhs2[i].length(); c++)
            {
                char sym = rhs2[i][c];
                if (isNonTerminal(sym) && !reachable[sym - 'A'])
                {
                    reachable[sym - 'A'] = true;
                    changed = true;
                }
            }
        }
    }
    cout << "Reachable non-terminals: ";
    for (int c = 0; c < 26; c++)
        if (reachable[c])
            cout << (char)('A' + c) << " ";
    cout << "\n";

    // simplified grammar: only rules whose LHS is reachable
    char sLhs[50];
    string sRhs[50];
    int sCount = 0;
    for (int i = 0; i < ruleCount2; i++)
    {
        if (reachable[lhs2[i] - 'A'])
        {
            sLhs[sCount] = lhs2[i];
            sRhs[sCount] = rhs2[i];
            sCount++;
        }
    }
    ruleCount = sCount;
    for (int i = 0; i < sCount; i++)
    {
        lhs[i] = sLhs[i];
        rhs[i] = sRhs[i];
    }
    printGrammar("After removing useless symbols");

    // ---- Step 2: eliminate epsilon-productions ----
    bool nullable[26] = {false};
    for (int i = 0; i < ruleCount; i++)
        if (rhs[i] == "eps")
            nullable[lhs[i] - 'A'] = true;
    changed = true;
    while (changed)
    {
        changed = false;
        for (int i = 0; i < ruleCount; i++)
        {
            if (rhs[i] == "eps")
                continue;
            bool allNullable = true;
            for (int c = 0; c < (int)rhs[i].length(); c++)
                if (!nullable[rhs[i][c] - 'A'])
                    allNullable = false;
            if (allNullable && !nullable[lhs[i] - 'A'])
            {
                nullable[lhs[i] - 'A'] = true;
                changed = true;
            }
        }
    }
    cout << "Nullable non-terminals: ";
    for (int c = 0; c < 26; c++)
        if (nullable[c])
            cout << (char)('A' + c) << " ";
    cout << "\n";

    char nLhs[100];
    string nRhs[100];
    int nCount = 0;
    for (int i = 0; i < ruleCount; i++)
    {
        if (rhs[i] == "eps")
            continue; // drop pure epsilon rules
        nLhs[nCount] = lhs[i];
        nRhs[nCount] = rhs[i];
        nCount++;

        // add a variant with each nullable symbol removed, one at a time
        for (int c = 0; c < (int)rhs[i].length(); c++)
        {
            if (nullable[rhs[i][c] - 'A'])
            {
                string variant = rhs[i].substr(0, c) + rhs[i].substr(c + 1);
                if (variant.length() == 0)
                    continue;
                bool exists = false;
                for (int k = 0; k < nCount; k++)
                    if (nLhs[k] == lhs[i] && nRhs[k] == variant)
                        exists = true;
                if (!exists)
                {
                    nLhs[nCount] = lhs[i];
                    nRhs[nCount] = variant;
                    nCount++;
                }
            }
        }
    }
    ruleCount = nCount;
    for (int i = 0; i < nCount; i++)
    {
        lhs[i] = nLhs[i];
        rhs[i] = nRhs[i];
    }
    printGrammar("After eliminating epsilon-productions");

    // ---- Step 3: eliminate unit productions (A -> B) ----
    char uLhs[100];
    string uRhs[100];
    int uCount = 0;
    for (int i = 0; i < ruleCount; i++)
    {
        if (rhs[i].length() == 1 && isNonTerminal(rhs[i][0]))
            continue; // skip unit rules
        uLhs[uCount] = lhs[i];
        uRhs[uCount] = rhs[i];
        uCount++;
    }

    // build the list of unit pairs (A,B) meaning A -> B is a unit production
    char pairFrom[50], pairTo[50];
    int pairCount = 0;
    for (int i = 0; i < ruleCount; i++)
    {
        if (rhs[i].length() == 1 && isNonTerminal(rhs[i][0]))
        {
            pairFrom[pairCount] = lhs[i];
            pairTo[pairCount] = rhs[i][0];
            pairCount++;
        }
    }
    // transitive closure of unit pairs
    changed = true;
    while (changed)
    {
        changed = false;
        for (int i = 0; i < pairCount; i++)
        {
            for (int j = 0; j < pairCount; j++)
            {
                if (pairTo[i] == pairFrom[j])
                {
                    bool exists = false;
                    for (int k = 0; k < pairCount; k++)
                        if (pairFrom[k] == pairFrom[i] && pairTo[k] == pairTo[j])
                            exists = true;
                    if (!exists)
                    {
                        pairFrom[pairCount] = pairFrom[i];
                        pairTo[pairCount] = pairTo[j];
                        pairCount++;
                        changed = true;
                    }
                }
            }
        }
    }
    // for each unit pair (A,B) copy over B's non-unit productions as A's
    for (int p = 0; p < pairCount; p++)
    {
        for (int i = 0; i < uCount; i++)
        {
            if (uLhs[i] == pairTo[p])
            {
                bool exists = false;
                for (int k = 0; k < uCount; k++)
                    if (uLhs[k] == pairFrom[p] && uRhs[k] == uRhs[i])
                        exists = true;
                if (!exists)
                {
                    uLhs[uCount] = pairFrom[p];
                    uRhs[uCount] = uRhs[i];
                    uCount++;
                }
            }
        }
    }
    ruleCount = uCount;
    for (int i = 0; i < uCount; i++)
    {
        lhs[i] = uLhs[i];
        rhs[i] = uRhs[i];
    }
    printGrammar("After eliminating unit-productions");

    // ---- Step 4: Convert to CNF (A -> BC or A -> a) ----
    char termVarLetter[26];
    bool hasTermVar[26] = {false}; // maps terminal -> substitute variable
    char nextTermVar = 'T';

    char cLhs[200];
    string cRhs[200];
    int cCount = 0;
    char newTermLhs[26];
    char newTermChar[26];
    int newTermCount = 0;

    char nextBinVar = 'Y'; // helper non-terminals for binarizing long RHS

    for (int i = 0; i < ruleCount; i++)
    {
        string r = rhs[i];
        if (r.length() == 1)
        {
            cLhs[cCount] = lhs[i];
            cRhs[cCount] = r;
            cCount++;
            continue;
        } // A -> a is fine

        // replace terminals with substitute variables
        string replaced = "";
        for (int c = 0; c < (int)r.length(); c++)
        {
            char ch = r[c];
            if (isNonTerminal(ch))
            {
                replaced += ch;
                continue;
            }
            if (!hasTermVar[ch - 'a'])
            {
                hasTermVar[ch - 'a'] = true;
                termVarLetter[ch - 'a'] = nextTermVar;
                newTermLhs[newTermCount] = nextTermVar;
                newTermChar[newTermCount] = ch;
                newTermCount++;
                nextTermVar++;
            }
            replaced += termVarLetter[ch - 'a'];
        }

        // binarize into rules of the form X -> YZ
        string cur = replaced;
        char curLhs = lhs[i];
        while (cur.length() > 2)
        {
            char binVar = nextBinVar++;
            string piece = "";
            piece += cur[0];
            piece += binVar;
            cLhs[cCount] = curLhs;
            cRhs[cCount] = piece;
            cCount++;
            curLhs = binVar;
            cur = cur.substr(1);
        }
        cLhs[cCount] = curLhs;
        cRhs[cCount] = cur;
        cCount++;
    }
    for (int i = 0; i < newTermCount; i++)
    {
        cLhs[cCount] = newTermLhs[i];
        cRhs[cCount] = string(1, newTermChar[i]);
        cCount++;
    }

    cout << "Terminal substitutions introduced: ";
    for (int i = 0; i < newTermCount; i++)
        cout << newTermLhs[i] << "->" << newTermChar[i] << "  ";
    cout << "\n";

    ruleCount = cCount;
    for (int i = 0; i < cCount; i++)
    {
        lhs[i] = cLhs[i];
        rhs[i] = cRhs[i];
    }
    printGrammar("Final grammar in Chomsky Normal Form (CNF)");

    cout << "Every rule is now of the form A -> BC or A -> a.\n";

    return 0;
}