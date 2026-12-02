#include <iostream>
using namespace std;

void solve() {
    int a, b, c;
    cin >> a >> b >> c;

    int sum = a + b + c;
    if (sum % 3 != 0) {
        cout << "NO\n";
        return;
    }

    int k = sum / 3;
    if (a == k - 1 && b == k && c == k + 1) {
        cout << "YES\n";
    } else {
        cout << "NO\n";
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