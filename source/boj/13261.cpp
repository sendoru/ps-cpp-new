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

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int L, G;
    cin >> L >> G;
    vector<ll> C(L);
    for (int i = 0; i < L; i++) {
        cin >> C[i];
    }

    vector<ll> pf_sum(L + 1, 0);
    for (int i = 1; i <= L; i++) {
        pf_sum[i] = pf_sum[i - 1] + C[i - 1];
    }

    vector<vector<ll>> dp(G + 1, vector<ll>(L + 1, LLONG_MAX));

    function<void(int, int, int, int, int)> solve =
        [&](int g, int l, int r, int lo, int hi) {
            if (l > r) {
                return;
            }

            int m = (l + r) / 2;
            int opt = -1;
            for (int i = lo; i <= min(hi, m); i++) {
                ll cost = dp[g - 1][i] + (pf_sum[m] - pf_sum[i]) * (m - i);
                if (cost < dp[g][m]) {
                    dp[g][m] = cost;
                    opt = i;
                }
            }

            solve(g, l, m - 1, lo, opt);
            solve(g, m + 1, r, opt, hi);
        };

    for (int i = 0; i <= L; i++) {
        dp[1][i] = (pf_sum[i] - pf_sum[0]) * i;
    }

    for (int g = 2; g <= G; g++) {
        solve(g, 0, L, 0, L);
    }

    ll ans = *max_element(dp[G].begin(), dp[G].end());

    cout << ans;

    return 0;
}