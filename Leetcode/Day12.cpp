#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

class Solution {
private:
    long long getGcd(long long a, long long b) {
        while (b != 0) {
            long long t = a % b;
            a = b;
            b = t;
        }
        return a;
    }

    long long getLcm(long long a, long long b) {
        if (a == 0 || b == 0) return 0;
        return (a / getGcd(a, b)) * b;
    }

public:
    int maxLength(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        int ans = 0;

        // Upper bound for lcm(1..10) * gcd(1..10) is 2520 * 10 = 25200.
        // Once prod exceeds this max possible lcm * gcd, no longer subarray starting at i can match.
        const long long maxTarget = 25200LL;

        for (int i = 0; i < n; ++i) {
            long long prod = 1;
            long long g = 0;
            long long l = 1;

            for (int j = i; j < n; ++j) {
                long long x = nums[j];
                if (prod > maxTarget / x) {
                    break;
                }
                prod *= x;
                g = (g == 0) ? x : getGcd(g, x);
                l = getLcm(l, x);

                if (prod == l * g) {
                    ans = max(ans, j - i + 1);
                }
            }
        }

        return ans;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Solution sol;

    vector<int> ex1 = {1, 2, 1, 2, 1, 1, 1};
    vector<int> ex2 = {2, 3, 4, 5, 6};
    vector<int> ex3 = {1, 2, 3, 1, 4, 5, 1};

    cout << "Example 1: " << sol.maxLength(ex1) << "\n"; // Expected: 5
    cout << "Example 2: " << sol.maxLength(ex2) << "\n"; // Expected: 3
    cout << "Example 3: " << sol.maxLength(ex3) << "\n"; // Expected: 5

    // Custom input test (optional):
    // int n;
    // if (cin >> n) {
    //     vector<int> nums(n);
    //     for (int i = 0; i < n; ++i) cin >> nums[i];
    //     cout << sol.maxLength(nums) << "\n";
    // }

    return 0;
}