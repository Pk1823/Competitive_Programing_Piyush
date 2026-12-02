#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<long long> h(n);
        for (auto &x : h) cin >> x;
        sort(h.begin(), h.end());

        vector<pair<long long, int>> d; // (value, count)
        for (int i = 0; i < n;) {
            int j = i;
            while (j < n && h[j] == h[i]) j++;
            d.push_back({h[i], j - i});
            i = j;
        }

        int m = d.size();
        int k = 0;
        for (auto &p : d) k += min(p.second, 2);

        vector<long long> res;
        res.reserve(n);

        // left chain (ascending, below max)
        for (int i = 0; i < m - 1; i++) res.push_back(d[i].first);
        // first max
        long long M = d[m - 1].first;
        int c = d[m - 1].second;
        res.push_back(M);
        // middle extras
        for (int i = 0; i < m; i++) {
            int cnt = d[i].second;
            int used = 1 + (cnt >= 2 ? 1 : 0);
            for (int j = 0; j < cnt - used; j++) res.push_back(d[i].first);
        }
        // second max
        if (c >= 2) res.push_back(M);
        // right chain (descending, below max)
        for (int i = m - 2; i >= 0; i--)
            if (d[i].second >= 2) res.push_back(d[i].first);

        cout << k << "\n";
        for (int i = 0; i < n; i++) cout << res[i] << " \n"[i == n - 1];
    }
    return 0;
}