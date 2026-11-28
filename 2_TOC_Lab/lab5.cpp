// Lab 5: Lexical Tokenizer (manual character classification, no <regex>)
// Classifies each token in a line as IDENTIFIER, NUMBER, OPERATOR, or PUNCTUATION
#include <iostream>
#include <string>
using namespace std;

bool isLetterOrUnderscore(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}
bool isDigitChar(char c)
{
    return c >= '0' && c <= '9';
}
bool isOperatorChar(char c)
{
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '=';
}
bool isPunctuationChar(char c)
{
    return c == '(' || c == ')' || c == ';' || c == ',' || c == '{' || c == '}';
}

void tokenizeLine(string line)
{
    cout << "Source line: " << line << "\n";
    cout << "  Token\t\tClass\n";
    cout << "  ------------------------\n";

    int i = 0;
    int n = (int)line.length();

    while (i < n)
    {
        char c = line[i];

        if (c == ' ' || c == '\t')
        {
            i++;
            continue;
        }

        if (isLetterOrUnderscore(c))
        {
            string token = "";
            while (i < n && (isLetterOrUnderscore(line[i]) || isDigitChar(line[i])))
            {
                token += line[i];
                i++;
            }
            cout << "  " << token << "\t\tIDENTIFIER\n";
        }
        else if (isDigitChar(c))
        {
            string token = "";
            while (i < n && isDigitChar(line[i]))
            {
                token += line[i];
                i++;
            }
            if (i < n && line[i] == '.')
            {
                token += '.';
                i++;
                while (i < n && isDigitChar(line[i]))
                {
                    token += line[i];
                    i++;
                }
            }
            cout << "  " << token << "\t\tNUMERIC_CONSTANT\n";
        }
        else if (isOperatorChar(c))
        {
            cout << "  " << c << "\t\tOPERATOR\n";
            i++;
        }
        else if (isPunctuationChar(c))
        {
            cout << "  " << c << "\t\tPUNCTUATION\n";
            i++;
        }
        else
        {
            cout << "  " << c << "\t\tUNKNOWN\n";
            i++;
        }
    }
    cout << "\n";
}

int main()
{
    cout << "=== Lab 5: Lexical Tokenizer ===\n\n";

    string sampleLines[] = {
        "int total = count1 + 25 * price;",
        "x2 = y - 3.14 / z;",
        "result = (a + b) * c;"};
    for (int i = 0; i < 3; i++)
        tokenizeLine(sampleLines[i]);

    cout << "Enter a line of code (type exit to quit):\n";
    string line;
    while (getline(cin, line))
    {
        if (line == "exit")
            break;
        if (line.length() > 0)
            tokenizeLine(line);
        cout << "Enter a line of code: ";
    }
    return 0;
}