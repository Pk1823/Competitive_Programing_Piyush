

#include <iostream>
#include <vector>
#include <numeric>
#include <utility>
#include <cstdint>

using namespace std;

struct DSU {
    vector<int> parent, sz;
    explicit DSU(int n) : parent(n + 1), sz(n + 1, 1) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }
    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a != b) {
            if (sz[a] < sz[b]) swap(a, b);
            parent[b] = a;
            sz[a] += sz[b];
        }
    }
};

void solve() {
    int n, m;
    if (!(cin >> n >> m)) return;

    DSU dsu(n);
    // State ID: 2 * (u - 1) + (col - 1), where col is in {1, 2}
    vector<vector<int>> adj(2 * n);

    for (int i = 0; i < m; ++i) {
        int u, v, c;
        cin >> u >> v >> c;
        dsu.unite(u, v);

        int prev_c = 3 - c;
        int from_u = 2 * (u - 1) + (prev_c - 1);
        int to_v = 2 * (v - 1) + (c - 1);
        adj[from_u].push_back(to_v);

        int from_v = 2 * (v - 1) + (prev_c - 1);
        int to_u = 2 * (u - 1) + (c - 1);
        adj[from_v].push_back(to_u);
    }

    // 0 = unvisited, 1 = on current path (visiting), 2 = finished
    vector<int> state(2 * n, 0);
    vector<uint8_t> comp_valid(n + 1, 0);

    for (int start = 0; start < 2 * n; ++start) {
        if (state[start] != 0) continue;

        struct Frame {
            int node;
            int idx;
        };
        vector<Frame> stk;
        vector<int> path;
        state[start] = 1;
        stk.push_back({start, 0});
        path.push_back(start);

        while (!stk.empty()) {
            int u = stk.back().node;
            int &idx = stk.back().idx;

            if (idx < static_cast<int>(adj[u].size())) {
                int v = adj[u][idx++];
                if (state[v] == 0) {
                    state[v] = 1;
                    stk.push_back({v, 0});
                    path.push_back(v);
                } else if (state[v] == 1) {
                    for (int k = static_cast<int>(path.size()) - 1; k >= 0; --k) {
                        int orig_vertex = (path[k] / 2) + 1;
                        comp_valid[dsu.find(orig_vertex)] = 1;
                        if (path[k] == v) break;
                    }
                }
            } else {
                state[u] = 2;
                path.pop_back();
                stk.pop_back();
            }
        }
    }

    int crez = 0;
    for (int i = 1; i <= n; ++i) {
        if (dsu.find(i) == i && comp_valid[i]) {
            ++crez;
        }
    }

    cout << crez << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        solve();
    }
    return 0;
}


































