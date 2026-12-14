class Solution {
    int count(const vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size(), res = 0;
        vector<int> dp = grid[m - 1];

        for (int r = m - 2; r >= 0; --r) {
            vector<int> next_dp(n, 0);
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 1) {
                    if (c > 0 && c + 1 < n) {
                        next_dp[c] = 1 + min({dp[c - 1], dp[c], dp[c + 1]});
                    } else {
                        next_dp[c] = 1;
                    }
                    res += next_dp[c] - 1;
                }
            }
            dp = move(next_dp);
        }
        return res;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        int total = count(grid);
        reverse(grid.begin(), grid.end());
        total += count(grid);
        return total;
    }
};