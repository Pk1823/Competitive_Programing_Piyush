#include <algorithm>
#include <iostream>
#include <vector>
// In a 2^r bracket, n-1 matches cost (n-1)*k.
// Each photo with w wins gets multiplier (w - 1), except the champion who gets +r.
// Sort array: assign -1 to the smallest 2^(r-1) elements, and largest multipliers (+r, r-2..0) to the largest elements.
using namespace std;

void solve() {
    int m;
    long long k;
    cin >> m >> k;
    vector<long long> a(m);
    for (int i = 0; i < m; ++i) {
        cin >> a[i];
    }

    sort(a.begin(), a.end());

    vector<long long> pref(m + 1, 0);
    for (int i = 0; i < m; ++i) {
        pref[i + 1] = pref[i] + a[i];
    }

    long long ans = 0; // n = 1 gives 0 comparisons and 0 resonance

    for (int r = 1; (1LL << r) <= m; ++r) {
        long long n = 1LL << r;
        long long half = 1LL << (r - 1);

        // Smallest `half` elements get multiplier -1
        long long score = -pref[half];

        int idx = m - 1;
        // Champion gets multiplier +r
        score += r * a[idx--];

        // Losers after w wins (1 <= w <= r - 1) get multiplier (w - 1)
        for (int w = r - 1; w >= 1; --w) {
            long long cnt = 1LL << (r - 1 - w);
            long long coeff = w - 1;
            for (long long c = 0; c < cnt; ++c) {
                score += coeff * a[idx--];
            }
        }

        score -= (n - 1) * k;
        ans = max(ans, score);
    }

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