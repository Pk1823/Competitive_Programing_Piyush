

#include <iostream>
#include <string>

using namespace std;

class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = static_cast<int>(hamsters.size());
        int buckets = 0;

        for (int i = 0; i < n; ++i) {
            if (hamsters[i] == 'H') {
                // Already fed by a bucket placed to the left
                if (i > 0 && hamsters[i - 1] == 'B') {
                    continue;
                }
                // Greedily place a bucket to the right so it may also feed i + 2
                if (i + 1 < n && hamsters[i + 1] == '.') {
                    hamsters[i + 1] = 'B';
                    ++buckets;
                } else if (i > 0 && hamsters[i - 1] == '.') {
                    hamsters[i - 1] = 'B';
                    ++buckets;
                } else {
                    return -1;
                }
            }
        }

        return buckets;
    }
};

int main() {
    Solution sol;

    string s1 = "H..H";
    string s2 = ".H.H.";
    string s3 = ".HHH.";

    cout << s1 << " -> " << sol.minimumBuckets(s1) << "\n"; // Expected: 2
    cout << s2 << " -> " << sol.minimumBuckets(s2) << "\n"; // Expected: 1
    cout << s3 << " -> " << sol.minimumBuckets(s3) << "\n"; // Expected: -1

    return 0;
}


// class Solution {
// public:
//     int minimumBuckets(string hamsters) {
//         int n = static_cast<int>(hamsters.size());
//         int buckets = 0;

//         for (int i = 0; i < n; ++i) {
//             if (hamsters[i] == 'H') {
//                 // Already fed by a bucket placed to the left
//                 if (i > 0 && hamsters[i - 1] == 'B') {
//                     continue;
//                 }
//                 // Greedily place a bucket to the right so it may also feed i + 2
//                 if (i + 1 < n && hamsters[i + 1] == '.') {
//                     hamsters[i + 1] = 'B';
//                     ++buckets;
//                 } else if (i > 0 && hamsters[i - 1] == '.') {
//                     hamsters[i - 1] = 'B';
//                     ++buckets;
//                 } else {
//                     return -1;
//                 }
//             }
//         }

//         return buckets;
//     }
// };