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

    ll n, s;
    cin >> n >> s;

    vector<vector<bool>> dp(n + 1, vector<bool>(s + 1));
    dp[2][0] = true;
    for (ll cur_cnt = 3; cur_cnt <= n; cur_cnt++) {
        for (ll pre_cnt = 2; pre_cnt < cur_cnt; pre_cnt++) {
            for (ll i = 0; i <= s; i++) {
                ll cnt_diff = cur_cnt - pre_cnt;
                ll pre_i = i - cnt_diff * (cnt_diff + 1) / 2;
                if (pre_i >= 0) {
                    dp[cur_cnt][i] = dp[cur_cnt][i] || dp[pre_cnt][pre_i];
                }
            }
        }
    }

    cout << (int)dp[n][s];

    return 0;
}