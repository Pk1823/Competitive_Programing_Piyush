#include <iostream>
#include <vector>
#include <cmath>
#include <numeric>
#include <algorithm>

using namespace std;

const int MAXN = 1000000;
bool is_sqfree[MAXN + 1];
int spf[MAXN + 1];

// Precompute smallest prime factors and square-free flags up to MAXN
void precompute() {
    for (int i = 1; i <= MAXN; ++i) {
        is_sqfree[i] = true;
    }
    for (int i = 2; i <= MAXN; ++i) {
        if (spf[i] == 0) {
            for (int j = i; j <= MAXN; j += i) {
                if (spf[j] == 0) spf[j] = i;
            }
            long long sq = 1LL * i * i;
            if (sq <= MAXN) {
                for (long long j = sq; j <= MAXN; j += sq) {
                    is_sqfree[j] = false;
                }
            }
        }
    }
}

void solve() {
    int n;
    cin >> n;

    // f[x] = floor(sqrt(n / x))
    vector<long long> f(n + 1);
    for (int i = 1; i <= n; ++i) {
        f[i] = static_cast<long long>(sqrt(static_cast<long double>(n) / i));
    }

    // Collect all square-free integers <= n
    vector<int> sqfree_nums;
    for (int i = 1; i <= n; ++i) {
        if (is_sqfree[i]) {
            sqfree_nums.push_back(i);
        }
    }

    // Build undirected edges (u, v) with u < v, gcd(u, v) = 1, and u * v <= n
    vector<pair<int, int>> edges;
    vector<int> deg(n + 1, 0);

    for (size_t i = 0; i < sqfree_nums.size(); ++i) {
        int u = sqfree_nums[i];
        int limit = n / u;
        if (limit <= u) break;

        for (size_t j = i + 1; j < sqfree_nums.size(); ++j) {
            int v = sqfree_nums[j];
            if (v > limit) break;
            if (std::gcd(u, v) == 1) {
                edges.emplace_back(u, v);
                deg[u]++;
                deg[v]++;
            }
        }
    }

    // Direct edges from lower degree to higher degree for fast triangle listing
    vector<vector<int>> adj(n + 1);
    for (auto [u, v] : edges) {
        if (deg[u] < deg[v] || (deg[u] == deg[v] && u < v)) {
            adj[u].push_back(v);
        } else {
            adj[v].push_back(u);
        }
    }

    // Case 1: u = v = w = 1
    long long ans = f[1] * f[1] * f[1];

    // Case 2: u, v, w pairwise distinct (enumerating triangles)
    vector<int> mark(n + 1, 0);
    for (int u : sqfree_nums) {
        if (adj[u].empty()) continue;

        for (int v : adj[u]) {
            mark[v] = u;
        }

        for (int v : adj[u]) {
            int uv = u * v;
            for (int w : adj[v]) {
                if (mark[w] == u) {
                    // Triangle {u, v, w} found; all 6 permutations are valid
                    ans += 6LL * f[uv] * f[v * w] * f[u * w];
                }
            }
        }
    }

    cout << ans << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    precompute();

    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}