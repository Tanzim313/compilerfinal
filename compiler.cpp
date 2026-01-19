#include <iostream>
#include <map>
#include <set>
#include <vector>
using namespace std;

map<char, vector<string>> grammar;
map<char, set<char>> FIRST, FOLLOW;
char start;

bool isNonTerminal(char c) {
    return (c >= 'A' && c <= 'Z');
}

/* FIRST Calculation */
void findFirst(char X) {
    for (string prod : grammar[X]) {
        for (int i = 0; i < prod.length(); i++) {
            char ch = prod[i];

            // If terminal
            if (!isNonTerminal(ch)) {
                FIRST[X].insert(ch);
                break;
            }

            // If non-terminal
            findFirst(ch);
            bool epsilonFound = false;

            for (char f : FIRST[ch]) {
                if (f == '#') epsilonFound = true;
                else FIRST[X].insert(f);
            }

            if (!epsilonFound) break;

            if (i == prod.length() - 1)
                FIRST[X].insert('#');
        }
    }
}

/* FOLLOW Calculation */
void findFollow(char X) {
    if (X == start)
        FOLLOW[X].insert('$');

    for (auto g : grammar) {
        char A = g.first;

        for (string prod : g.second) {
            for (int i = 0; i < prod.length(); i++) {
                if (prod[i] == X) {

                    // Case: symbol followed by terminal
                    if (i + 1 < prod.length() && !isNonTerminal(prod[i + 1])) {
                        FOLLOW[X].insert(prod[i + 1]);
                    }

                    // Case: symbol followed by non-terminal
                    else if (i + 1 < prod.length()) {
                        char next = prod[i + 1];
                        for (char f : FIRST[next]) {
                            if (f != '#')
                                FOLLOW[X].insert(f);
                        }
                        if (FIRST[next].count('#'))
                            for (char f : FOLLOW[A])
                                FOLLOW[X].insert(f);
                    }

                    // Case: symbol at end
                    else {
                        for (char f : FOLLOW[A])
                            FOLLOW[X].insert(f);
                    }
                }
            }
        }
    }
}

int main() {
    int n;
    cout << "Enter number of productions: ";
    cin >> n;

    cout << "Enter productions (Example: S->AB|a , use # for epsilon)\n";

    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        char lhs = s[0];
        if (i == 0) start = lhs;

        string rhs = s.substr(3);
        string temp = "";

        for (char c : rhs) {
            if (c == '|') {
                grammar[lhs].push_back(temp);
                temp = "";
            } else temp += c;
        }
        grammar[lhs].push_back(temp);
    }

    for (auto g : grammar)
        findFirst(g.first);

    for (auto g : grammar)
        findFollow(g.first);

    cout << "\nFIRST Sets:\n";
    for (auto g : FIRST) {
        cout << "FIRST(" << g.first << ") = { ";
        for (char c : g.second) cout << c << " ";
        cout << "}\n";
    }

    cout << "\nFOLLOW Sets:\n";
    for (auto g : FOLLOW) {
        cout << "FOLLOW(" << g.first << ") = { ";
        for (char c : g.second) cout << c << " ";
        cout << "}\n";
    }

    return 0;
}
