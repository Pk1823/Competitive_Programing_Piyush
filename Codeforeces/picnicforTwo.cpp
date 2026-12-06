#include<iostream>
#include<numeric>
using namespace std;

void solve() {
    long long l, a, b;
    cin >> l >> a >> b;
    
    long long ga = std :: gcd(a, l);
    long long gb = std::gcd(b, l);
    long long lcm_g = std::lcm(ga, gb);

    cout << (l / lcm_g )  << '\n' ;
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