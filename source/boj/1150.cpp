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
    vector<int> s(n);
    for (int i = 0; i < n; i++) {
        cin >> s[i];
    }

    vector<vector<int>> dp(2, vector<int>(n + 1, 2e9));
    dp[0] = vector<int>(n + 1, 0);
    for (int i = 1; i <= k; i++) {
        int upper = n - 2 * (k - i);
        dp[i % 2][2 * i - 1] = 2e9;
        for (int j = 2 * i; j <= upper; j++) {
            dp[i % 2][j] = min(dp[(i - 1) % 2][j - 2] + s[j - 1] - s[j - 2], dp[i % 2][j - 1]);
        }
    }

    cout << dp[k % 2][n] << '\n';

    return 0;
}