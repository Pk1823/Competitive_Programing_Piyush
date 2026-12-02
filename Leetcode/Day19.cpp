#include <algorithm>
#include <numeric>

class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long la = a, lb = b, lc = c;

        // Portable GCD that works across all C++ versions
        auto get_gcd = [](long long x, long long y) -> long long {
            if (x < 0) x = -x;
            if (y < 0) y = -y;
            while (y != 0) {
                long long r = x % y;
                x = y;
                y = r;
            }
            return x;
        };

/*
 * Approach: LeetCode 1201 - Ugly Number III
 * 1. Binary Search on Answer: Count of numbers <= x divisible by a, b, or c is monotonic.
 *    Search smallest x in [1, 2e9] such that count(x) >= n.
 * 2. Inclusion-Exclusion:
 *    count(x) = floor(x/a) + floor(x/b) + floor(x/c)
 *             - floor(x/lcm(a,b)) - floor(x/lcm(b,c)) - floor(x/lcm(a,c))
 *             + floor(x/lcm(a,b,c))
 * 3. Overflow Guard: Cap large LCMs at 4e18 using long long so intermediate math stays safe.
 * Time: O(log(2e9) + log(min(a,b,c))), Space: O(1)
 */

     

        auto safe_lcm = [&](long long x, long long y) -> long long {
            if (x == 0 || y == 0) return 0;
            long long g = get_gcd(x, y);
            if (x / g > 4000000000000000000LL / y) {
                return 4000000000000000000LL;
            }
            return (x / g) * y;
        };

        long long ab = safe_lcm(la, lb);
        long long bc = safe_lcm(lb, lc);
        long long ac = safe_lcm(la, lc);
        long long abc = safe_lcm(ab, lc);

        // Count multiples of a, b, or c up to x using inclusion-exclusion
        auto count_ugly = [&](long long x) -> long long {
            return (x / la) + (x / lb) + (x / lc)
                 - (x / ab) - (x / bc) - (x / ac)
                 + (x / abc);
        };

        // Binary search the smallest value with at least n ugly numbers <= mid
        long long low = 1, high = 2000000000LL;
        long long ans = high;

        while (low <= high) {
            long long mid = low + (high - low) / 2;
            if (count_ugly(mid) >= n) {
                ans = mid;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }

        return static_cast<int>(ans);
    }
};