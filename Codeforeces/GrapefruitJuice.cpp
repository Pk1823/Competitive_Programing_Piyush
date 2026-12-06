#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

long long max_joy(int n, int k, long long p, vector<long long>& a) {
    sort(a.begin(), a.end());

    vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        pref[i + 1] = pref[i] + a[i];
    }

    long long ans = pref[n]; // 0 glasses: eat all grapefruits fresh
    int max_glasses = n / k;

    for (int m = 1; m <= max_glasses; ++m) {
        int r = m * k;
        long long fresh_sum = pref[n] - pref[r];
        long long juice_points = static_cast<long long>(m) * p;
        ans = max(ans, fresh_sum + juice_points);
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Sample test input from the problem
    string sample = R"(7
4 2 10
3 1 4 2
3 3 100
10 20 30
3 1 5
2 3 1
4 2 5
3 1 1 1
3 2 10
9 1 2
2 2 4
8 7
4 2 5
1 1 9 9
)";

    istringstream iss(sample);
    int t;
    if (!(iss >> t)) return 0;

    while (t--) {
        int n, k;
        long long p;
        iss >> n >> k >> p;
        vector<long long> a(n);
        for (int i = 0; i < n; ++i) {
            iss >> a[i];
        }
        cout << max_joy(n, k, p, a) << '\n';
    }

    return 0;
}