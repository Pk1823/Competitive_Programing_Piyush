#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = static_cast<int>(items.size());
        vector<int> outCount(n, 0);
        int minPrice = items[0][1];

        for (int i = 0; i < n; ++i) {
            minPrice = min(minPrice, items[i][1]);
            for (int j = 0; j < n; ++j) {
                if (i != j && items[j][0] % items[i][0] == 0) {
                    ++outCount[i];
                }
            }
        }

        // dp[c] = max items (1 bought + free copies) from a subset of items costing c
        vector<int> dp(budget + 1, 0);
        for (int i = 0; i < n; ++i) {
            int cost = items[i][1];
            int gain = 1 + outCount[i];
            for (int c = budget; c >= cost; --c) {
                dp[c] = max(dp[c], dp[c - cost] + gain);
            }
        }

        int ans = 0;
        for (int c = 0; c <= budget; ++c) {
            int extra = (budget - c) / minPrice;
            ans = max(ans, dp[c] + extra);
        }

        return ans;
    }
};