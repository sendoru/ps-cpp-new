// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n;
    cin >> n;
    vector<string> v(n);
    for (int i = 0; i < n; i++) {
        cin >> v[i];
    }

    int zero_cnt = 0;
    for (auto x : v) {
        if (x == "0") {
            zero_cnt++;
        }
    }

    if (zero_cnt == n) {
        cout << 0;
        return 0;
    }

    sort(v.begin(), v.end(), [](const string &a, const string &b) {
        return a + b > b + a;
    });

    for (auto x : v) {
        cout << x;
    }

    return 0;
}