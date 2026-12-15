// class Solution {
// public:
//     long long maxProduct(vector<int>& nums) {
//         long long m1 = 0, m2 = 0;
//         for (int x : nums) {
//             long long val = llabs((long long)x);
//             if (val >= m1) {
//                 m2 = m1;
//                 m1 = val;
//             } else if (val > m2) {
//                 m2 = val;
//             }
//         }
//         return 100000LL * m1 * m2;
//     }
// };




#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long m1 = 0, m2 = 0;
        for (int x : nums) {
            long long val = llabs((long long)x);
            if (val >= m1) {
                m2 = m1;
                m1 = val;
            } else if (val > m2) {
                m2 = val;
            }
        }
        return 100000LL * m1 * m2;
    }
};

int main() {
    Solution sol;
    vector<int> t1 = {-5, 7, 0};
    vector<int> t2 = {-4, -2, -1, -3};
    vector<int> t3 = {0, 10, 0};

    cout << sol.maxProduct(t1) << "\n"; // 3500000
    cout << sol.maxProduct(t2) << "\n"; // 1200000
    cout << sol.maxProduct(t3) << "\n"; // 0
    return 0;
}


