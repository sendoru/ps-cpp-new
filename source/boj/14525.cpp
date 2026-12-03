// #include "atcoder/all"
#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
const ll MOD9 = 998244353;
const ll MOD1 = (ll)1e9 + 7;

ll modpow(ll a, ll b, ll m) {
    ll res = 1;
    while (b) {
        if (b & 1)
            res = res * a % m;
        a = a * a % m;
        b >>= 1;
    }
    return res;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<string> s1(n), s2(n);
    for (int i = 0; i < n; i++) {
        cin >> s1[i];
    }
    for (int i = 0; i < n; i++) {
        cin >> s2[i];
    }

    int ans = m;
    int lo = 1, hi = m;

    while (lo <= hi) {
        int len = (lo + hi) / 2;
        bool ok = false;
        vector<ll> h1(n), h2(n);
        for (int i = 0; i < n; i++) {
            h1[i] = 0;
            h2[i] = 0;
            for (int j = 0; j < len; j++) {
                h1[i] = (h1[i] * 37 + (s1[i][j] - 'A')) % MOD9;
                h2[i] = (h2[i] * 37 + (s2[i][j] - 'A')) % MOD9;
            }
        }
        for (int l = 0, r = len; r <= m; l++, r++) {
            set<ll> st;
            for (int i = 0; i < n; i++) {
                st.insert(h1[i]);
            }
            bool found = false;
            for (int i = 0; i < n; i++) {
                if (st.find(h2[i]) != st.end()) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                ok = true;
                break;
            }
            if (r < m) {
                for (int i = 0; i < n; i++) {
                    h1[i] = (h1[i] * 37 + (s1[i][r] - 'A')) % MOD9;
                    h1[i] = (h1[i] - modpow(37, len, MOD9) * (s1[i][l] - 'A') % MOD9 + MOD9) % MOD9;
                    h2[i] = (h2[i] * 37 + (s2[i][r] - 'A')) % MOD9;
                    h2[i] = (h2[i] - modpow(37, len, MOD9) * (s2[i][l] - 'A') % MOD9 + MOD9) % MOD9;
                }
            }
        }

        if (ok) {
            ans = min(ans, len);
            hi = len - 1;
        } else {
            lo = len + 1;
        }
    }

    cout << ans;

    return 0;
}