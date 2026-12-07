// #include <iostream>
// #include <numeric>

// using namespace std;

// void solve() {
//     long long l, a, b;
//     cin >> l >> a >> b;

//     long long ga = std::gcd(a, l);
//     long long gb = std::gcd(b, l);
//     long long lcm_g = std::lcm(ga, gb);

//     cout << (l / lcm_g) << '\n';
// }

// int main() {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);

//     int t;
//     cin >> t;
//     while (t--) {
//         solve();
//     }
//     return 0;
// }



#include <iostream>

using namespace std;

long long gcd_ll(long long a, long long b) {
    while (b != 0) {
        long long rem = a % b;
        a = b;
        b = rem;
    }
    return a;
}

long long lcm_ll(long long a, long long b) {
    return (a / gcd_ll(a, b)) * b;
}

void solve() {
    long long l, a, b;
    cin >> l >> a >> b;

    long long ga = gcd_ll(a, l);
    long long gb = gcd_ll(b, l);
    long long lcm_g = lcm_ll(ga, gb);

    cout << (l / lcm_g) << '\n';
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