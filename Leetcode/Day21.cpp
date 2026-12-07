#include <iostream>
#include <string>
#include <cmath>
#include <vector>

using namespace std;

class Solution {
private:
    bool areConsecutive(char a, char b) {
        int d = abs(a - b);
        return d == 1 || d == 25;
    }

public:
    string resultingString(string s) {
        string ans;
        ans.reserve(s.size());

        for (char c : s) {
            if (!ans.empty() && areConsecutive(ans.back(), c)) {
                ans.pop_back();
            } else {
                ans.push_back(c);
            }
        }

        return ans;
    }
};

int main() {
    Solution sol;
    vector<string> tests = {"abc", "adcb", "zadb"};

    for (const string& t : tests) {
        cout << "Input: \"" << t << "\" -> Output: \"" << sol.resultingString(t) << "\"\n";
    }

    // Optional: read custom input from terminal
    string custom;
    if (cin >> custom) {
        cout << "Custom Output: \"" << sol.resultingString(custom) << "\"\n";
    }

    return 0;
}