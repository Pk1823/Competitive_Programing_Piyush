#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> x(n), y(n);
    for (int i = 0; i < n; ++i) cin >> x[i];
    for (int i = 0; i < n; ++i) cin >> y[i];

    long long dp_S = 0; // Optimal d from current index onward if Sunny is on the left
    long long dp_A = 0; // Optimal d from current index onward if Aubrey is on the left

    for (int i = n - 1; i >= 0; --i) {
        long long next_S = dp_S;
        long long next_A = dp_A;

        // Sunny is on the left: wants to maximize d
        long long buy_S = (x[i] - y[i]) + next_S;
        long long skip_S = next_A;
        dp_S = max(buy_S, skip_S);

        // Aubrey is on the left: wants to minimize d
        // Sunny is on the right (+y[i]), Aubrey is on the left (-x[i]) -> delta_d = y[i] - x[i]
        long long buy_A = (y[i] - x[i]) + next_A;
        long long skip_A = next_S;
        dp_A = min(buy_A, skip_A);
    }

    if (dp_S > 0) {
        cout << "Sunny\n";
    } else if (dp_S < 0) {
        cout << "Aubrey\n";
    } else {
        cout << "Draw\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}