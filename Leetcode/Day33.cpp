#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = static_cast<int>(land.size());
        int n = static_cast<int>(land[0].size());
        vector<vector<int>> ans;

        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (land[r][c] == 1) {
                    int r2 = r;
                    int c2 = c;

                    while (c2 + 1 < n && land[r][c2 + 1] == 1) {
                        ++c2;
                    }

                    while (r2 + 1 < m && land[r2 + 1][c] == 1) {
                        ++r2;
                    }

                    for (int i = r; i <= r2; ++i) {
                        for (int j = c; j <= c2; ++j) {
                            land[i][j] = 0;
                        }
                    }

                    ans.push_back({r, c, r2, c2});
                }
            }
        }

        return ans;
    }
};

void printGroups(const vector<vector<int>>& groups) {
    cout << "[";
    for (size_t i = 0; i < groups.size(); ++i) {
        cout << "[" << groups[i][0] << "," << groups[i][1] << ","
             << groups[i][2] << "," << groups[i][3] << "]";
        if (i + 1 < groups.size()) {
            cout << ",";
        }
    }
    cout << "]\n";
}

int main() {
    Solution sol;

    vector<vector<int>> land1 = {{1, 0, 0}, {0, 1, 1}, {0, 1, 1}};
    printGroups(sol.findFarmland(land1)); // Expected: [[0,0,0,0],[1,1,2,2]]

    vector<vector<int>> land2 = {{1, 1}, {1, 1}};
    printGroups(sol.findFarmland(land2)); // Expected: [[0,0,1,1]]

    vector<vector<int>> land3 = {{0}};
    printGroups(sol.findFarmland(land3)); // Expected: []

    return 0;
}