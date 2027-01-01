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

    int n, k;
    cin >> n >> k;
    vector<vector<ll>> q(n, vector<ll>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> q[i][j];
        }
    }

    vector<vector<ll>> pf_sum(n + 1, vector<ll>(n + 1));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            pf_sum[i + 1][j + 1] = q[i][j] + pf_sum[i][j + 1] + pf_sum[i + 1][j] - pf_sum[i][j];
        }
    }

    vector<vector<ll>> dp(k + 1, vector<ll>(n + 1, 1e18));

    function<void(int, int, int, int, int)> solve =
        [&](int g, int l, int r, int lo, int hi) {
            if (l > r) {
                return;
            }

            int m = (l + r) / 2;
            int opt = -1;
            for (int i = lo; i <= min(hi, m); i++) {
                ll cost = dp[g - 1][i] + (pf_sum[m][m] - pf_sum[m][i] - pf_sum[i][m] + pf_sum[i][i]);
                if (cost < dp[g][m]) {
                    dp[g][m] = cost;
                    opt = i;
                }
            }

            solve(g, l, m - 1, lo, opt);
            solve(g, m + 1, r, opt, hi);
        };

    for (int i = 0; i <= n; i++) {
        dp[1][i] = pf_sum[i][i];
    }

    for (int g = 2; g <= k; g++) {
        solve(g, 0, n, 0, n);
    }

    cout << dp.back().back() / 2;

    return 0;
}