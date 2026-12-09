#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

long long ceil_div(long long a, long long b) {
    return (a + b - 1) / b;
}

void solve() {
    int n;
    long long x;
    cin >> n >> x;

    vector<long long> a(n), hits(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        hits[i] = ceil_div(a[i], x);
    }

    // Sort hit counts to examine smallest vs. largest health requirements
    vector<long long> sorted_hits = hits;
    sort(sorted_hits.begin(), sorted_hits.end());

    // Plug in your verified greedy/sorting minimum spell-card calculation here
    long long ans = 0;
    cout << ans << '\n';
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