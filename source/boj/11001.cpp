// #include "atcoder/all"
#pragma GCC optimize("Ofast")
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

ll ans = 0;
vector<ll> t, v;
ll n, d;

void solve(ll s, ll e, ll lo, ll hi) {
    if (s > e) {
        return;
    }

    ll m = (s + e) / 2;
    ll idx = max(lo, m - d);
    ll opt = 0;
    for (int i = idx; i <= hi && i <= m; i++) {
        if (t[m] * (m - i) + v[i] > opt) {
            opt = t[m] * (m - i) + v[i];
            idx = i;
        }
    }

    ans = max(ans, opt);
    solve(s, m - 1, lo, idx);
    solve(m + 1, e, idx, hi);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n >> d;
    t.resize(n);
    v.resize(n);

    for (int i = 0; i < n; i++) {
        cin >> t[i];
    }
    for (int i = 0; i < n; i++) {
        cin >> v[i];
    }

    solve(0, n - 1, 0, n - 1);
    cout << ans;

    return 0;
}