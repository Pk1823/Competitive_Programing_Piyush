#include <algorithm>
#include <iostream>

using namespace std;

static long long max_damage_in_moves(int total_moves) {
    long long best = 0;
    for (int charges = 0; charges <= total_moves; ++charges) {
        int attacks = total_moves - charges;
        long long dmg = 0;
        if (attacks <= charges) {
            dmg = 1LL * attacks * (1 + charges) - 1LL * attacks * (attacks - 1) / 2;
        } else {
            dmg = 1LL * charges * (charges + 1) / 2 + attacks;
        }
        best = max(best, dmg);
    }
    return best;
}

void solve() {
    long long x;
    cin >> x;

    int ans = 1;
    while (max_damage_in_moves(ans) < x) {
        ++ans;
    }
    cout << ans << "\n";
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