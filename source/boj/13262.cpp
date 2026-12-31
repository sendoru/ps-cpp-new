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

    int N, K;
    cin >> N >> K;
    vector<ll> C(N);
    for (int i = 0; i < N; i++) {
        cin >> C[i];
    }

    vector<vector<ll>> range_or(N, vector<ll>(N));
    for (int i = 0; i < N; i++) {
        range_or[i][i] = C[i];
        for (int j = i + 1; j < N; j++) {
            range_or[i][j] = range_or[i][j - 1] | C[j];
        }
    }

    vector<vector<ll>> dp(K + 1, vector<ll>(N, LLONG_MAX));

    function<void(int, int, int, int, int)> solve =
        [&](int n, int l, int r, int lo, int hi) {
            if (l > r) {
                return;
            }

            int m = (l + r) / 2;
            int opt = -1;
            for (int i = lo; i <= min(hi, m); i++) {
                ll cost = dp[n - 1][i - 1] - range_or[i][m];
                if (cost < dp[n][m]) {
                    dp[n][m] = cost;
                    opt = i;
                }
            }

            solve(n, l, m - 1, lo, opt);
            solve(n, m + 1, r, opt, hi);
        };

    for (int i = 0; i < N; i++) {
        dp[1][i] = -range_or[0][i];
    }

    for (int g = 2; g <= K; g++) {
        solve(g, g - 1, N - 1, g - 1, N - 1);
    }

    cout << -dp[K][N - 1];

    return 0;
}